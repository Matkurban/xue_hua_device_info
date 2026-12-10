import Darwin
import Foundation
import Network

final class NetworkInfoCollector {
    private let pathMonitor = NWPathMonitor()
    private let monitorQueue = DispatchQueue(label: "xue_hua_device_info.network")
    private let pathLock = NSLock()
    private var currentPath: NWPath?

    deinit {
        stop()
    }

    func start() {
        pathMonitor.pathUpdateHandler = { [weak self] path in
            guard let self else { return }
            self.pathLock.lock()
            self.currentPath = path
            self.pathLock.unlock()
        }
        pathMonitor.start(queue: monitorQueue)
    }

    func stop() {
        pathMonitor.pathUpdateHandler = nil
        pathMonitor.cancel()
    }

    func collect() -> WireNetworkInfo {
        pathLock.lock()
        let latestPath = currentPath
        pathLock.unlock()
        let path = latestPath ?? pathMonitor.currentPath

        let connectionType: WireNetworkConnectionType
        let networkType: String
        if path.status != .satisfied {
            connectionType = .none
            networkType = "none"
        } else if path.usesInterfaceType(.wifi) {
            connectionType = .wifi
            networkType = "wifi"
        } else if path.usesInterfaceType(.wiredEthernet) {
            connectionType = .ethernet
            networkType = "ethernet"
        } else if path.usesInterfaceType(.cellular) {
            connectionType = .cellular
            networkType = "cellular"
        } else {
            connectionType = .unknown
            networkType = "unknown"
        }

        if connectionType == .none {
            return WireNetworkInfo(
                ipAddress: nil,
                connectionType: connectionType,
                networkType: networkType,
                macAddress: nil,
                interfaceName: nil
            )
        }

        let resolved = localIPv4(preferCellular: networkType == "cellular")
        return WireNetworkInfo(
            ipAddress: resolved?.ip,
            connectionType: connectionType,
            networkType: networkType,
            macAddress: nil,
            interfaceName: resolved?.interfaceName
        )
    }

    /// Prefer en0 (Wi-Fi); for cellular prefer pdp_ip*. Skip loopback, down interfaces,
    /// RFC 3927 link-local (169.254/16), and Clash-style fake-IP (198.18.0.0/15).
    private func localIPv4(preferCellular: Bool) -> (ip: String, interfaceName: String)? {
        var ifaddr: UnsafeMutablePointer<ifaddrs>?
        guard getifaddrs(&ifaddr) == 0, let first = ifaddr else { return nil }
        defer { freeifaddrs(ifaddr) }

        var bestEn0: (String, String)?
        var bestEn: (String, String)?
        var bestCellular: (String, String)?
        var bestOther: (String, String)?

        var ptr: UnsafeMutablePointer<ifaddrs>? = first
        while let current = ptr {
            defer { ptr = current.pointee.ifa_next }
            let flags = current.pointee.ifa_flags
            guard (flags & UInt32(IFF_UP)) != 0,
                  (flags & UInt32(IFF_LOOPBACK)) == 0,
                  let addr = current.pointee.ifa_addr,
                  addr.pointee.sa_family == UInt8(AF_INET)
            else { continue }

            let name = String(cString: current.pointee.ifa_name)
            guard name == "en0" || name.hasPrefix("en") || name.hasPrefix("pdp_ip") else {
                continue
            }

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
            guard status == 0 else { continue }
            let candidate = String(cString: hostname)
            guard !IPv4AddressFilter.isUnusable(candidate) else { continue }

            if name == "en0" {
                bestEn0 = (candidate, name)
            } else if name.hasPrefix("en") {
                if bestEn == nil { bestEn = (candidate, name) }
            } else if name.hasPrefix("pdp_ip") {
                if bestCellular == nil { bestCellular = (candidate, name) }
            } else if bestOther == nil {
                bestOther = (candidate, name)
            }
        }

        if preferCellular {
            return bestCellular ?? bestEn0 ?? bestEn ?? bestOther
        }
        return bestEn0 ?? bestEn ?? bestCellular ?? bestOther
    }
}
