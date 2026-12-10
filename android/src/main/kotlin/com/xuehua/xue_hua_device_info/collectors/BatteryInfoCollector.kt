package com.xuehua.xue_hua_device_info.collectors

import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.os.BatteryManager
import com.xuehua.xue_hua_device_info.WireBatteryChargingState
import com.xuehua.xue_hua_device_info.WireBatteryHealthStatus
import com.xuehua.xue_hua_device_info.WireBatteryInfo
import com.xuehua.xue_hua_device_info.helpers.BatteryValueMapper

/** Collects Android battery level, charging state, and health metadata. */
internal class BatteryInfoCollector(private val context: Context) {
    fun collect(): WireBatteryInfo {
        val intent = context.registerReceiver(null, IntentFilter(Intent.ACTION_BATTERY_CHANGED))
        val present = intent?.getBooleanExtra(BatteryManager.EXTRA_PRESENT, true) ?: true
        if (!present) {
            return WireBatteryInfo(
                level = null,
                isCharging = null,
                chargingState = WireBatteryChargingState.UNKNOWN,
                healthStatus = WireBatteryHealthStatus.UNKNOWN,
                health = null,
                hasBattery = false,
            )
        }

        val batteryManager = context.getSystemService(Context.BATTERY_SERVICE) as? BatteryManager
        val rawCapacity =
            batteryManager?.getIntProperty(BatteryManager.BATTERY_PROPERTY_CAPACITY)
                ?: Int.MIN_VALUE
        val intentLevel = intent?.getIntExtra(BatteryManager.EXTRA_LEVEL, -1) ?: -1
        val intentScale = intent?.getIntExtra(BatteryManager.EXTRA_SCALE, -1) ?: -1
        val level = BatteryValueMapper.resolveBatteryLevel(rawCapacity, intentLevel, intentScale)

        val status = intent?.getIntExtra(BatteryManager.EXTRA_STATUS, -1) ?: -1
        val isCharging =
            status == BatteryManager.BATTERY_STATUS_CHARGING ||
                status == BatteryManager.BATTERY_STATUS_FULL
        val healthCode = intent?.getIntExtra(BatteryManager.EXTRA_HEALTH, -1) ?: -1

        return WireBatteryInfo(
            level = level,
            isCharging = isCharging,
            chargingState = BatteryValueMapper.mapChargingState(status),
            healthStatus = BatteryValueMapper.mapBatteryHealthStatus(healthCode),
            health = BatteryValueMapper.mapBatteryHealth(healthCode),
            hasBattery = true,
        )
    }
}
