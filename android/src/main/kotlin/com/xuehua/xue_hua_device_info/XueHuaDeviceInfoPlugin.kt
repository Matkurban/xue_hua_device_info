package com.xuehua.xue_hua_device_info

import com.xuehua.xue_hua_device_info.collectors.BatteryInfoCollector
import com.xuehua.xue_hua_device_info.collectors.DeviceInfoCollector
import com.xuehua.xue_hua_device_info.collectors.DisplayInfoCollector
import com.xuehua.xue_hua_device_info.collectors.NetworkInfoCollector
import com.xuehua.xue_hua_device_info.collectors.StorageInfoCollector
import io.flutter.embedding.engine.plugins.FlutterPlugin

/** XueHuaDeviceInfoPlugin implemented with Pigeon JNI Native Interop HostApi. */
class XueHuaDeviceInfoPlugin :
    FlutterPlugin,
    XueHuaDeviceInfoHostApi {
    private lateinit var deviceInfoCollector: DeviceInfoCollector
    private lateinit var batteryInfoCollector: BatteryInfoCollector
    private lateinit var networkInfoCollector: NetworkInfoCollector
    private lateinit var storageInfoCollector: StorageInfoCollector
    private lateinit var displayInfoCollector: DisplayInfoCollector

    override fun onAttachedToEngine(flutterPluginBinding: FlutterPlugin.FlutterPluginBinding) {
        val context = flutterPluginBinding.applicationContext
        deviceInfoCollector = DeviceInfoCollector(context)
        batteryInfoCollector = BatteryInfoCollector(context)
        networkInfoCollector = NetworkInfoCollector(context)
        storageInfoCollector = StorageInfoCollector()
        displayInfoCollector = DisplayInfoCollector(context)
        XueHuaDeviceInfoHostApiRegistrar().register(this, flutterPluginBinding)
    }

    override fun onDetachedFromEngine(binding: FlutterPlugin.FlutterPluginBinding) {
        XueHuaDeviceInfoHostApiRegistrar().unregister(this, binding)
    }

    override fun getDeviceInfo(): WireDeviceInfo = runCatchingNative { deviceInfoCollector.collect() }

    override fun getBatteryInfo(): WireBatteryInfo = runCatchingNative { batteryInfoCollector.collect() }

    override fun getNetworkInfo(): WireNetworkInfo = runCatchingNative { networkInfoCollector.collect() }

    override fun getStorageInfo(): WireStorageInfo = runCatchingNative { storageInfoCollector.collect() }

    override fun getDisplayInfo(): WireDisplayInfo = runCatchingNative { displayInfoCollector.collect() }

    private inline fun <T> runCatchingNative(block: () -> T): T {
        try {
            return block()
        } catch (e: FlutterError) {
            throw e
        } catch (e: Exception) {
            throw FlutterError("native_error", e.message, null)
        }
    }
}
