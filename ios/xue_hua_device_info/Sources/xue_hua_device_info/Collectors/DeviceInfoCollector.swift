import Darwin
import UIKit

struct DeviceInfoCollector {
    func collect() -> WireDeviceInfo {
        var systemInfo = utsname()
        uname(&systemInfo)
        let machineMirror = Mirror(reflecting: systemInfo.machine)
        let machine = machineMirror.children.reduce(into: "") { result, element in
            guard let value = element.value as? Int8, value != 0 else { return }
            result.append(Character(UnicodeScalar(UInt8(bitPattern: value))))
        }
        #if arch(arm64)
            let arch = "arm64"
        #elseif arch(x86_64)
            let arch = "x86_64"
        #else
            let arch = "unknown"
        #endif

        return MainThreadExecutor.run {
            let device = UIDevice.current
            // iOS does not expose a hardware serial number via public APIs.
            return WireDeviceInfo(
                deviceId: device.identifierForVendor?.uuidString,
                manufacturer: "Apple",
                model: machine.isEmpty ? device.model : machine,
                serial: nil,
                name: device.name,
                operatingSystem: "ios",
                osVersion: device.systemVersion,
                architecture: arch
            )
        }
    }
}
