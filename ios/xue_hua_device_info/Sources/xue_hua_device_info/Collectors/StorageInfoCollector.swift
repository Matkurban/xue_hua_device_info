import Foundation

struct StorageInfoCollector {
    func collect() -> WireStorageInfo {
        let url = URL(fileURLWithPath: NSHomeDirectory())
        let values = try? url.resourceValues(forKeys: [
            .volumeTotalCapacityKey,
            .volumeAvailableCapacityForImportantUsageKey,
        ])
        let total = Int64(values?.volumeTotalCapacity ?? 0)
        let free = Int64(values?.volumeAvailableCapacityForImportantUsage ?? 0)
        return WireStorageInfo(
            totalBytes: total,
            freeBytes: free,
            mediumType: .internalStorage,
            storageType: "internal"
        )
    }
}
