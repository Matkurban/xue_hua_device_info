import Foundation
import IOKit

enum IOKitRegistryHelper {
    static var mainPort: mach_port_t {
        if #available(macOS 12.0, *) {
            return kIOMainPortDefault
        }
        return mach_port_t(MACH_PORT_NULL)
    }

    static func platformExpertProperties() -> [String: String] {
        let service = IOServiceGetMatchingService(
            mainPort,
            IOServiceMatching("IOPlatformExpertDevice")
        )
        guard service != 0 else { return [:] }
        defer { IOObjectRelease(service) }

        var result: [String: String] = [:]
        if let uuid = IORegistryEntryCreateCFProperty(
            service,
            "IOPlatformUUID" as CFString,
            kCFAllocatorDefault,
            0
        )?.takeRetainedValue() as? String {
            result["IOPlatformUUID"] = uuid
        }
        if let serial = IORegistryEntryCreateCFProperty(
            service,
            kIOPlatformSerialNumberKey as CFString,
            kCFAllocatorDefault,
            0
        )?.takeRetainedValue() as? String {
            result["IOPlatformSerialNumber"] = serial
        }
        if let modelData = IORegistryEntryCreateCFProperty(
            service,
            "model" as CFString,
            kCFAllocatorDefault,
            0
        )?.takeRetainedValue() as? Data {
            let bytes = [UInt8](modelData)
            if let end = bytes.firstIndex(of: 0) {
                result["model"] = String(bytes: bytes[..<end], encoding: .utf8)
            } else {
                result["model"] = String(data: modelData, encoding: .utf8)
            }
        }
        return result
    }

    static func networkMediaType(forBSDName bsdName: String) -> String? {
        guard let matching = IOBSDNameMatching(mainPort, 0, bsdName) else {
            return nil
        }
        let service = IOServiceGetMatchingService(mainPort, matching)
        guard service != 0 else { return nil }
        defer { IOObjectRelease(service) }

        var parent: io_service_t = 0
        let kr = IORegistryEntryGetParentEntry(service, kIOServicePlane, &parent)
        guard kr == KERN_SUCCESS, parent != 0 else { return nil }
        defer { IOObjectRelease(parent) }

        if let type = IORegistryEntryCreateCFProperty(
            parent,
            "IOName" as CFString,
            kCFAllocatorDefault,
            0
        )?.takeRetainedValue() as? String {
            return type
        }
        if let type = IORegistryEntryCreateCFProperty(
            parent,
            "CFBundleIdentifier" as CFString,
            kCFAllocatorDefault,
            0
        )?.takeRetainedValue() as? String {
            return type
        }
        return nil
    }
}
