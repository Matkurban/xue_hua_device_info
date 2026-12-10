import Darwin
import Foundation
import SystemConfiguration

struct NetworkInfoCollector {
    func collect() -> WireNetworkInfo {
        let interfaces = collectActiveInterfaces()
        guard let selected = selectNetworkInterface(from: interfaces) else {
            return WireNetworkInfo(
                ipAddress: nil,
                connectionType: .none,
                networkType: "none",
                macAddress: nil,
                interfaceName: nil
            )
        }

        let netType = networkType(forBSDName: selected.name)
        let connType: WireNetworkConnectionType
        switch netType {
        case "wifi":
            connType = .wifi
        case "ethernet":
            connType = .ethernet
        case "cellular":
            connType = .cellular
        default:
            connType = .unknown
        }

        return WireNetworkInfo(
            ipAddress: selected.ip,
            connectionType: connType,
            networkType: netType,
            macAddress: selected.mac,
            interfaceName: selected.name
        )
    }

    /// Single `getifaddrs()` pass collecting usable IPv4 and MAC addresses for all
    /// `IFF_UP && !IFF_LOOPBACK` interfaces.
    private func collectActiveInterfaces() -> [String: (ip: String?, mac: String?)] {
        var ifaddr: UnsafeMutablePointer<ifaddrs>?
        guard getifaddrs(&ifaddr) == 0, let first = ifaddr else { return [:] }
        defer { freeifaddrs(ifaddr) }

        var result: [String: (ip: String?, mac: String?)] = [:]
        var ptr: UnsafeMutablePointer<ifaddrs>? = first
        while let current = ptr {
            defer { ptr = current.pointee.ifa_next }
            let flags = current.pointee.ifa_flags
            guard (flags & UInt32(IFF_UP)) != 0,
                  (flags & UInt32(IFF_LOOPBACK)) == 0,
                  let addr = current.pointee.ifa_addr
            else { continue }

            let name = String(cString: current.pointee.ifa_name)
            let family = addr.pointee.sa_family
            var entry = result[name] ?? (ip: nil, mac: nil)

            if family == UInt8(AF_INET), entry.ip == nil {
                var hostname = [CChar](repeating: 0, count: Int(NI_MAXHOST))
                let status = getnameinfo(
                    addr,
                    socklen_t(addr.pointee.sa_len),
                    &hostname,
                    socklen_t(hostname.count),
                    nil,
                    0,
                    NI_NUMERICHOST
                )
                if status == 0 {
                    let candidate = String(cString: hostname)
                    if !IPv4AddressFilter.isUnusable(candidate) {
                        entry.ip = candidate
                    }
                }
            } else if family == UInt8(AF_LINK), entry.mac == nil {
                let sdl = UnsafeRawPointer(addr).bindMemory(to: sockaddr_dl.self, capacity: 1)
                let nlen = Int(sdl.pointee.sdl_nlen)
                let alen = Int(sdl.pointee.sdl_alen)
                if alen == 6 {
                    let dataOffset = MemoryLayout<sockaddr_dl>.offset(of: \sockaddr_dl.sdl_data) ?? 8
                    let macPtr = UnsafeRawPointer(sdl).advanced(by: dataOffset + nlen)
                        .assumingMemoryBound(to: UInt8.self)
                    let bytes = UnsafeBufferPointer(start: macPtr, count: 6)
                    entry.mac = bytes.map { String(format: "%02x", $0) }.joined(separator: ":")
                }
            }

            result[name] = entry
        }
        return result
    }

    /// Pick one BSD interface: prefer SCDynamicStore PrimaryInterface when it has a
    /// usable IPv4; otherwise the best physical `en*` / `eth*` with a real address.
    private func selectNetworkInterface(
        from interfaces: [String: (ip: String?, mac: String?)]
    ) -> (name: String, ip: String, mac: String?)? {
        if let primary = primaryIPv4Interface(),
           !isVirtualInterface(primary),
           let info = interfaces[primary],
           let ip = info.ip
        {
            return (primary, ip, info.mac)
        }

        var best: (name: String, ip: String, mac: String?, score: Int)?
        for (name, info) in interfaces {
            guard !isVirtualInterface(name), let ip = info.ip else { continue }
            var score = 10
            if name == "en0" { score += 50 }
            if name.hasPrefix("en") || name.hasPrefix("eth") { score += 20 }
            if best == nil || score > best!.score {
                best = (name, ip, info.mac, score)
            }
        }
        guard let best else { return nil }
        return (best.name, best.ip, best.mac)
    }

    private func primaryIPv4Interface() -> String? {
        guard let store = SCDynamicStoreCreate(nil, "xue_hua_device_info" as CFString, nil, nil),
              let global =
              SCDynamicStoreCopyValue(store, "State:/Network/Global/IPv4" as CFString)
                  as? [String: Any],
              let primary = global["PrimaryInterface"] as? String
        else {
            return nil
        }
        return primary
    }

    private func isVirtualInterface(_ name: String) -> Bool {
        let prefixes = [
            "utun", "ipsec", "ppp", "awdl", "llw", "bridge", "vmenet",
            "ap", "anpi", "gif", "stf", "tun", "tap", "vmnet",
        ]
        if name == "lo0" || name == "lo" { return true }
        for prefix in prefixes where name.hasPrefix(prefix) {
            return true
        }
        return false
    }

    /// Prefer SCNetworkInterfaceGetInterfaceType (SystemConfiguration); fall back to BSD name heuristics.
    private func networkType(forBSDName bsdName: String) -> String {
        if let type = scInterfaceType(forBSDName: bsdName) {
            if type == kSCNetworkInterfaceTypeIEEE80211 as String {
                return "wifi"
            }
            if type == kSCNetworkInterfaceTypeEthernet as String
                || type == kSCNetworkInterfaceTypeBond as String
                || type == kSCNetworkInterfaceTypeVLAN as String
            {
                return "ethernet"
            }
            if type == kSCNetworkInterfaceTypeWWAN as String {
                return "cellular"
            }
        }

        if bsdName.hasPrefix("bridge") || bsdName.hasPrefix("eth") {
            return "ethernet"
        }
        if bsdName.hasPrefix("en") {
            return interfaceIsBuiltInEthernet(bsdName) ? "ethernet" : "wifi"
        }
        return "unknown"
    }

    private func scInterfaceType(forBSDName bsdName: String) -> String? {
        guard let all = SCNetworkInterfaceCopyAll() as? [SCNetworkInterface] else {
            return nil
        }
        for iface in all {
            if let name = SCNetworkInterfaceGetBSDName(iface) as String?, name == bsdName {
                return SCNetworkInterfaceGetInterfaceType(iface) as String?
            }
        }
        return nil
    }

    /// Prefer IOKit media type; fall back to common Thunderbolt/USB ethernet naming.
    private func interfaceIsBuiltInEthernet(_ bsdName: String) -> Bool {
        if bsdName.hasPrefix("en"), bsdName != "en0",
           let media = IOKitRegistryHelper.networkMediaType(forBSDName: bsdName)
        {
            if media.localizedCaseInsensitiveContains("Ethernet") {
                return true
            }
            if media.localizedCaseInsensitiveContains("IEEE80211")
                || media.localizedCaseInsensitiveContains("AirPort")
            {
                return false
            }
        }
        return false
    }
}
