#include "xue_hua_device_info_plugin.h"

#include <memory>

namespace xue_hua_device_info {

// static
void XueHuaDeviceInfoPlugin::RegisterWithRegistrar(
    flutter::PluginRegistrarWindows* registrar) {
  auto plugin = std::make_unique<XueHuaDeviceInfoPlugin>(registrar->messenger());
  XueHuaDeviceInfoHostApi::SetUp(registrar->messenger(), plugin.get());
  registrar->AddPlugin(std::move(plugin));
}

XueHuaDeviceInfoPlugin::XueHuaDeviceInfoPlugin(
    flutter::BinaryMessenger* messenger)
    : messenger_(messenger) {}

XueHuaDeviceInfoPlugin::~XueHuaDeviceInfoPlugin() {
  if (messenger_ != nullptr) {
    XueHuaDeviceInfoHostApi::SetUp(messenger_, nullptr);
  }
}

ErrorOr<WireDeviceInfo> XueHuaDeviceInfoPlugin::GetDeviceInfo() {
  return device_collector_.Collect();
}

ErrorOr<WireBatteryInfo> XueHuaDeviceInfoPlugin::GetBatteryInfo() {
  return battery_collector_.Collect();
}

ErrorOr<WireNetworkInfo> XueHuaDeviceInfoPlugin::GetNetworkInfo() {
  return network_collector_.Collect();
}

ErrorOr<WireStorageInfo> XueHuaDeviceInfoPlugin::GetStorageInfo() {
  return storage_collector_.Collect();
}

ErrorOr<WireDisplayInfo> XueHuaDeviceInfoPlugin::GetDisplayInfo() {
  return display_collector_.Collect();
}

}  // namespace xue_hua_device_info
