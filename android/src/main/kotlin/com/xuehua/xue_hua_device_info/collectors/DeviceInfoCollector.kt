package com.xuehua.xue_hua_device_info.collectors

import android.annotation.SuppressLint
import android.content.Context
import android.os.Build
import android.provider.Settings
import com.xuehua.xue_hua_device_info.WireDeviceInfo

/** Collects core Android device hardware and OS metadata. */
internal class DeviceInfoCollector(private val context: Context) {
    @SuppressLint("HardwareIds")
    fun collect(): WireDeviceInfo {
        val androidId =
            Settings.Secure.getString(context.contentResolver, Settings.Secure.ANDROID_ID)
        val deviceName =
            if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N_MR1) {
                Settings.Global.getString(context.contentResolver, Settings.Global.DEVICE_NAME)
                    ?: Build.MODEL
            } else {
                Build.MODEL
            }
        val abi = Build.SUPPORTED_ABIS.firstOrNull()
        return WireDeviceInfo(
            deviceId = androidId,
            manufacturer = Build.MANUFACTURER,
            model = Build.MODEL,
            serial = null,
            name = deviceName,
            operatingSystem = "android",
            osVersion = Build.VERSION.RELEASE,
            architecture = abi,
        )
    }
}
