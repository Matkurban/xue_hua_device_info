#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "collectors/battery_info_collector.h"

namespace xue_hua_device_info {

ErrorOr<WireBatteryInfo> BatteryInfoCollector::Collect() const {
  SYSTEM_POWER_STATUS status = {};
  if (!GetSystemPowerStatus(&status) || status.BatteryFlag == 128) {
    return WireBatteryInfo(WireBatteryChargingState::kUnknown,
                           WireBatteryHealthStatus::kUnknown, false);
  }

  // BatteryFlag == 255 indicates unknown status; bit 8 is set in 255, so treat
  // it explicitly instead of inferring charging state from `(BatteryFlag & 8)`.
  if (status.BatteryFlag == 255) {
    const bool has_battery = status.BatteryLifePercent != 255;
    WireBatteryInfo info(WireBatteryChargingState::kUnknown,
                         WireBatteryHealthStatus::kUnknown, has_battery);
    if (has_battery) {
      info.set_level(static_cast<double>(status.BatteryLifePercent));
    }
    return info;
  }

  const bool is_charging = (status.BatteryFlag & 8) != 0;
  WireBatteryChargingState charging_state =
      is_charging ? WireBatteryChargingState::kCharging
                  : WireBatteryChargingState::kDischarging;
  if (!is_charging && status.ACLineStatus == 1) {
    charging_state = status.BatteryLifePercent == 100
                         ? WireBatteryChargingState::kFull
                         : WireBatteryChargingState::kNotCharging;
  }

  WireBatteryInfo info(charging_state, WireBatteryHealthStatus::kUnknown, true);
  if (status.BatteryLifePercent != 255) {
    info.set_level(static_cast<double>(status.BatteryLifePercent));
  }
  info.set_is_charging(is_charging);
  return info;
}

}  // namespace xue_hua_device_info
