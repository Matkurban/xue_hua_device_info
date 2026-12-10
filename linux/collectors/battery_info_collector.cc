#include "collectors/battery_info_collector.h"

#include <string>

#include "helpers/battery_reader.h"
#include "models/battery_reading.h"

namespace xue_hua_device_info {

namespace {

const gchar* NullOrCString(const std::string& value) {
  return value.empty() ? nullptr : value.c_str();
}

XueHuaDeviceInfoWireBatteryChargingState ResolveBatteryChargingState(
    const BatteryReading& battery) {
  if (battery.status == "Charging") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_CHARGING_STATE_CHARGING;
  }
  if (battery.status == "Discharging") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_CHARGING_STATE_DISCHARGING;
  }
  if (battery.status == "Full") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_CHARGING_STATE_FULL;
  }
  if (battery.status == "Not charging") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_CHARGING_STATE_NOT_CHARGING;
  }
  return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_CHARGING_STATE_UNKNOWN;
}

XueHuaDeviceInfoWireBatteryHealthStatus ResolveBatteryHealthStatus(
    const std::string& health) {
  if (health == "Good") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_GOOD;
  }
  if (health == "Overheat") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_OVERHEAT;
  }
  if (health == "Dead") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_DEAD;
  }
  if (health == "Over voltage") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_OVER_VOLTAGE;
  }
  if (health == "Unspecified failure") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_UNSPECIFIED_FAILURE;
  }
  if (health == "Cold") {
    return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_COLD;
  }
  return XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_UNKNOWN;
}

}  // namespace

XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetBatteryInfoResponse*
BatteryInfoCollector::Collect() {
  const BatteryReading battery = ReadBattery();
  if (!battery.found) {
    g_autoptr(XueHuaDeviceInfoWireBatteryInfo) info =
        xue_hua_device_info_wire_battery_info_new(
            nullptr, nullptr,
            XUE_HUA_DEVICE_INFO_WIRE_BATTERY_CHARGING_STATE_UNKNOWN,
            XUE_HUA_DEVICE_INFO_WIRE_BATTERY_HEALTH_STATUS_UNKNOWN, nullptr,
            FALSE);
    return xue_hua_device_info_xue_hua_device_info_host_api_get_battery_info_response_new(
        info);
  }

  gdouble level = battery.level;
  gboolean is_charging = battery.is_charging ? TRUE : FALSE;
  const XueHuaDeviceInfoWireBatteryChargingState charging_state =
      ResolveBatteryChargingState(battery);
  const XueHuaDeviceInfoWireBatteryHealthStatus health_status =
      ResolveBatteryHealthStatus(battery.health);

  g_autoptr(XueHuaDeviceInfoWireBatteryInfo) info =
      xue_hua_device_info_wire_battery_info_new(
          &level, &is_charging, charging_state, health_status,
          NullOrCString(battery.health), TRUE);
  return xue_hua_device_info_xue_hua_device_info_host_api_get_battery_info_response_new(
      info);
}

}  // namespace xue_hua_device_info
