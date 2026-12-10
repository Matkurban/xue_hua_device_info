#ifndef FLUTTER_PLUGIN_XUE_HUA_DEVICE_INFO_PLUGIN_H_
#define FLUTTER_PLUGIN_XUE_HUA_DEVICE_INFO_PLUGIN_H_

#include <flutter/binary_messenger.h>
#include <flutter/plugin_registrar_windows.h>

#include "collectors/battery_info_collector.h"
#include "collectors/device_info_collector.h"
#include "collectors/display_info_collector.h"
#include "collectors/network_info_collector.h"
#include "collectors/storage_info_collector.h"
#include "messages.g.h"

namespace xue_hua_device_info {

class XueHuaDeviceInfoPlugin : public flutter::Plugin,
                               public XueHuaDeviceInfoHostApi {
 public:
  static void RegisterWithRegistrar(flutter::PluginRegistrarWindows* registrar);

  explicit XueHuaDeviceInfoPlugin(
      flutter::BinaryMessenger* messenger = nullptr);

  ~XueHuaDeviceInfoPlugin() override;

  // Disallow copy and assign.
  XueHuaDeviceInfoPlugin(const XueHuaDeviceInfoPlugin&) = delete;
  XueHuaDeviceInfoPlugin& operator=(const XueHuaDeviceInfoPlugin&) = delete;

  // XueHuaDeviceInfoHostApi implementation.
  ErrorOr<WireDeviceInfo> GetDeviceInfo() override;
  ErrorOr<WireBatteryInfo> GetBatteryInfo() override;
  ErrorOr<WireNetworkInfo> GetNetworkInfo() override;
  ErrorOr<WireStorageInfo> GetStorageInfo() override;
  ErrorOr<WireDisplayInfo> GetDisplayInfo() override;

 private:
  flutter::BinaryMessenger* messenger_ = nullptr;
  DeviceInfoCollector device_collector_;
  BatteryInfoCollector battery_collector_;
  NetworkInfoCollector network_collector_;
  StorageInfoCollector storage_collector_;
  DisplayInfoCollector display_collector_;
};

}  // namespace xue_hua_device_info

#endif  // FLUTTER_PLUGIN_XUE_HUA_DEVICE_INFO_PLUGIN_H_
