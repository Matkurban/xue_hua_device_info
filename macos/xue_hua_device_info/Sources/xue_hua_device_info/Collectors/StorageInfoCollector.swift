import DiskArbitration
import Foundation
import IOKit
import IOKit.storage

struct StorageInfoCollector {
    func collect() -> WireStorageInfo {
        let url = URL(fileURLWithPath: "/")
        let values = try? url.resourceValues(forKeys: [
            .volumeTotalCapacityKey,
            .volumeAvailableCapacityForImportantUsageKey,
            .volumeAvailableCapacityKey,
        ])
        let total = Int64(values?.volumeTotalCapacity ?? 0)
        let free = Int64(
            values?.volumeAvailableCapacityForImportantUsage
                ?? Int64(values?.volumeAvailableCapacity ?? 0)
        )
        let detectedType = detectStorageType()
        let medium: WireStorageMediumType
        switch detectedType {
        case "ssd":
            medium = .ssd
        case "hdd":
            medium = .hdd
        default:
            medium = .unknown
        }
        return WireStorageInfo(
            totalBytes: total,
            freeBytes: free,
            mediumType: medium,
            storageType: detectedType
        )
    }

    /// IOKit Device Characteristics `Medium Type` via DiskArbitration -> IOMedia
    /// (kIOPropertyMediumTypeSolidStateKey / RotationalKey).
    private func detectStorageType() -> String? {
        guard let session = DASessionCreate(kCFAllocatorDefault) else { return nil }
        let path = URL(fileURLWithPath: "/") as CFURL
        guard let disk = DADiskCreateFromVolumePath(kCFAllocatorDefault, session, path) else {
            return nil
        }
        let media = DADiskCopyIOMedia(disk)
        guard media != 0 else { return nil }
        defer { IOObjectRelease(media) }

        guard let chars = IORegistryEntrySearchCFProperty(
            media,
            kIOServicePlane,
            kIOPropertyDeviceCharacteristicsKey as CFString,
            kCFAllocatorDefault,
            IOOptionBits(kIORegistryIterateRecursively | kIORegistryIterateParents)
        ) as? [String: Any]
        else {
            return nil
        }

        guard let medium = chars[kIOPropertyMediumTypeKey] as? String else { return nil }
        if medium == kIOPropertyMediumTypeSolidStateKey {
            return "ssd"
        }
        if medium == kIOPropertyMediumTypeRotationalKey {
            return "hdd"
        }
        return nil
    }
}
