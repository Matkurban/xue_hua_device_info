import UIKit

struct BatteryInfoCollector {
    func collect() -> WireBatteryInfo {
        MainThreadExecutor.run {
            let device = UIDevice.current
            let wasEnabled = device.isBatteryMonitoringEnabled
            if !wasEnabled {
                device.isBatteryMonitoringEnabled = true
            }
            defer {
                if !wasEnabled {
                    device.isBatteryMonitoringEnabled = false
                }
            }

            let level = device.batteryLevel
            let levelPercent: Double? = level < 0 ? nil : Double(level) * 100.0
            let isCharging: Bool?
            let chargingState: WireBatteryChargingState
            switch device.batteryState {
            case .charging:
                isCharging = true
                chargingState = .charging
            case .full:
                isCharging = true
                chargingState = .full
            case .unplugged:
                isCharging = false
                chargingState = .discharging
            case .unknown:
                isCharging = nil
                chargingState = .unknown
            @unknown default:
                isCharging = nil
                chargingState = .unknown
            }
            // UIDevice has no public battery-health API.
            return WireBatteryInfo(
                level: levelPercent,
                isCharging: isCharging,
                chargingState: chargingState,
                healthStatus: .unknown,
                health: nil,
                hasBattery: levelPercent != nil || isCharging != nil
            )
        }
    }
}
