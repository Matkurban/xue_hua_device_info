package com.xuehua.xue_hua_device_info.helpers

import com.xuehua.xue_hua_device_info.WireBatteryChargingState
import com.xuehua.xue_hua_device_info.WireBatteryHealthStatus

/** Pure battery value sanitization and mapping helpers for unit testing. */
internal object BatteryValueMapper {
    /** Maps BatteryManager capacity to 0-100, or null when unavailable. */
    fun sanitizeBatteryLevel(raw: Int): Double? = if (raw in 0..100) raw.toDouble() else null

    /**
     * Computes percentage (0.0..100.0) from Sticky Intent EXTRA_LEVEL and EXTRA_SCALE,
     * returning null when invalid.
     */
    fun computeLevelFromIntent(rawLevel: Int, rawScale: Int): Double? {
        if (rawLevel < 0 || rawScale <= 0) return null
        val pct = (rawLevel * 100.0) / rawScale.toDouble()
        return pct.coerceIn(0.0, 100.0)
    }

    /**
     * Resolves battery level preferring BatteryManager capacity, falling back to
     * Sticky Intent EXTRA_LEVEL / EXTRA_SCALE.
     */
    fun resolveBatteryLevel(
        managerCapacity: Int,
        intentLevel: Int,
        intentScale: Int,
    ): Double? = sanitizeBatteryLevel(managerCapacity) ?: computeLevelFromIntent(intentLevel, intentScale)

    /**
     * Maps [android.os.BatteryManager] EXTRA_HEALTH codes to Dart strings.
     * Unknown / unrecognized codes become `"unknown"`.
     */
    fun mapBatteryHealth(healthCode: Int): String =
        when (healthCode) {
            // BatteryManager.BATTERY_HEALTH_* constants (keep numeric to stay Context-free).
            2 -> "good" // BATTERY_HEALTH_GOOD
            3 -> "overheat" // BATTERY_HEALTH_OVERHEAT
            4 -> "dead" // BATTERY_HEALTH_DEAD
            5 -> "over_voltage" // BATTERY_HEALTH_OVER_VOLTAGE
            6 -> "unspecified_failure" // BATTERY_HEALTH_UNSPECIFIED_FAILURE
            7 -> "cold" // BATTERY_HEALTH_COLD
            else -> "unknown" // includes BATTERY_HEALTH_UNKNOWN (1) and missing (-1)
        }

    /** Maps [android.os.BatteryManager] EXTRA_HEALTH codes to [WireBatteryHealthStatus]. */
    fun mapBatteryHealthStatus(healthCode: Int): WireBatteryHealthStatus =
        when (healthCode) {
            2 -> WireBatteryHealthStatus.GOOD
            3 -> WireBatteryHealthStatus.OVERHEAT
            4 -> WireBatteryHealthStatus.DEAD
            5 -> WireBatteryHealthStatus.OVER_VOLTAGE
            6 -> WireBatteryHealthStatus.UNSPECIFIED_FAILURE
            7 -> WireBatteryHealthStatus.COLD
            else -> WireBatteryHealthStatus.UNKNOWN
        }

    /** Maps [android.os.BatteryManager] EXTRA_STATUS codes to [WireBatteryChargingState]. */
    fun mapChargingState(statusCode: Int): WireBatteryChargingState =
        when (statusCode) {
            2 -> WireBatteryChargingState.CHARGING // BATTERY_STATUS_CHARGING
            3 -> WireBatteryChargingState.DISCHARGING // BATTERY_STATUS_DISCHARGING
            4 -> WireBatteryChargingState.NOT_CHARGING // BATTERY_STATUS_NOT_CHARGING
            5 -> WireBatteryChargingState.FULL // BATTERY_STATUS_FULL
            else -> WireBatteryChargingState.UNKNOWN
        }
}
