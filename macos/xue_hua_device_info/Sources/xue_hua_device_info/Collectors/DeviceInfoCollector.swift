import Darwin
import Foundation

struct DeviceInfoCollector {
    func collect() -> WireDeviceInfo {
        let platform = IOKitRegistryHelper.platformExpertProperties()
        let osVer = ProcessInfo.processInfo.operatingSystemVersion
        let osVersionString = "\(osVer.majorVersion).\(osVer.minorVersion).\(osVer.patchVersion)"
        #if arch(arm64)
            let arch = "arm64"
        #elseif arch(x86_64)
            let arch = "x86_64"
        #else
            let arch = "unknown"
        #endif

        return WireDeviceInfo(
            deviceId: platform["IOPlatformUUID"],
            manufacturer: "Apple",
            model: platform["model"] ?? sysctlString("hw.model"),
            serial: platform["IOPlatformSerialNumber"],
            name: Host.current().localizedName,
            operatingSystem: "macos",
            osVersion: osVersionString,
            architecture: arch
        )
    }

    private func sysctlString(_ name: String) -> String? {
        var size = 0
        guard sysctlbyname(name, nil, &size, nil, 0) == 0, size > 0 else { return nil }
        var buffer = [CChar](repeating: 0, count: size)
        guard sysctlbyname(name, &buffer, &size, nil, 0) == 0 else { return nil }
        return String(cString: buffer)
    }
}
