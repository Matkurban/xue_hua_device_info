import Foundation
import IOKit.ps

struct BatteryInfoCollector {
    /// Prefer an internal battery that is present (IOPSKeys.h).
    func collect() -> WireBatteryInfo {
        guard let snapshot = IOPSCopyPowerSourcesInfo()?.takeRetainedValue(),
              let sources = IOPSCopyPowerSourcesList(snapshot)?.takeRetainedValue() as? [CFTypeRef]
        else {
            return emptyBattery()
        }

        var chosen: [String: Any]?
        for source in sources {
            guard let description = IOPSGetPowerSourceDescription(snapshot, source)?
                .takeUnretainedValue() as? [String: Any]
            else { continue }
            let present = description[kIOPSIsPresentKey as String] as? Bool ?? true
            guard present else { continue }
            let type = description[kIOPSTypeKey as String] as? String
            if type == kIOPSInternalBatteryType {
                chosen = description
                break
            }
            if chosen == nil {
                chosen = description
            }
        }

        guard let description = chosen else { return emptyBattery() }

        let current = description[kIOPSCurrentCapacityKey as String] as? Int
        let maxCap = description[kIOPSMaxCapacityKey as String] as? Int
        let level: Double?
        if let current, let maxCap, maxCap > 0 {
            let pct = (Double(current) / Double(maxCap)) * 100.0
            level = min(100.0, max(0.0, pct))
        } else if let current, (0...100).contains(current) {
            level = Double(current)
        } else {
            level = nil
        }

        let isCharging = description[kIOPSIsChargingKey as String] as? Bool
        let isCharged = description[kIOPSIsChargedKey as String] as? Bool ?? false
        let chargingState: WireBatteryChargingState
        if isCharged {
            chargingState = .full
        } else if isCharging == true {
            chargingState = .charging
        } else if isCharging == false {
            chargingState = .discharging
        } else {
            chargingState = .unknown
        }

        let health = description[kIOPSBatteryHealthKey as String] as? String
        let healthStatus: WireBatteryHealthStatus
        switch health?.lowercased() {
        case "good":
            healthStatus = .good
        case "fair":
            healthStatus = .fair
        case "poor", "check battery":
            healthStatus = .poor
        default:
            healthStatus = .unknown
        }

        return WireBatteryInfo(
            level: level,
            isCharging: isCharging,
            chargingState: chargingState,
            healthStatus: healthStatus,
            health: health,
            hasBattery: true
        )
    }

    private func emptyBattery() -> WireBatteryInfo {
        WireBatteryInfo(
            level: nil,
            isCharging: nil,
            chargingState: .unknown,
            healthStatus: .unknown,
            health: nil,
            hasBattery: false
        )
    }
}
