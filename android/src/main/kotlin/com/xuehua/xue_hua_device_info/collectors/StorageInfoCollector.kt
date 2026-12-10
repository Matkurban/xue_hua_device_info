package com.xuehua.xue_hua_device_info.collectors

import android.os.Environment
import android.os.StatFs
import com.xuehua.xue_hua_device_info.WireStorageInfo
import com.xuehua.xue_hua_device_info.WireStorageMediumType

/** Collects Android internal storage capacity details. */
internal class StorageInfoCollector {
    fun collect(): WireStorageInfo {
        val path = Environment.getDataDirectory()
        val stat = StatFs(path.path)
        val total = stat.blockCountLong * stat.blockSizeLong
        val free = stat.availableBlocksLong * stat.blockSizeLong
        return WireStorageInfo(
            totalBytes = total,
            freeBytes = free,
            mediumType = WireStorageMediumType.INTERNAL_STORAGE,
            storageType = "internal",
        )
    }
}
