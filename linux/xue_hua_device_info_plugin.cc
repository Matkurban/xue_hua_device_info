#include "include/xue_hua_device_info/xue_hua_device_info_plugin.h"

#include <flutter_linux/flutter_linux.h>

#include "collectors/battery_info_collector.h"
#include "collectors/device_info_collector.h"
#include "collectors/display_info_collector.h"
#include "collectors/network_info_collector.h"
#include "collectors/storage_info_collector.h"
#include "messages.g.h"

#define XUE_HUA_DEVICE_INFO_PLUGIN(obj) \
  (G_TYPE_CHECK_INSTANCE_CAST((obj), xue_hua_device_info_plugin_get_type(), \
                              XueHuaDeviceInfoPlugin))

struct _XueHuaDeviceInfoPlugin {
  GObject parent_instance;
};

G_DEFINE_TYPE(XueHuaDeviceInfoPlugin, xue_hua_device_info_plugin,
              g_object_get_type())

static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetDeviceInfoResponse*
HandleGetDeviceInfo(gpointer /*user_data*/) {
  return xue_hua_device_info::DeviceInfoCollector::Collect();
}

static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetBatteryInfoResponse*
HandleGetBatteryInfo(gpointer /*user_data*/) {
  return xue_hua_device_info::BatteryInfoCollector::Collect();
}

static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetNetworkInfoResponse*
HandleGetNetworkInfo(gpointer /*user_data*/) {
  return xue_hua_device_info::NetworkInfoCollector::Collect();
}

static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetStorageInfoResponse*
HandleGetStorageInfo(gpointer /*user_data*/) {
  return xue_hua_device_info::StorageInfoCollector::Collect();
}

static XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetDisplayInfoResponse*
HandleGetDisplayInfo(gpointer /*user_data*/) {
  return xue_hua_device_info::DisplayInfoCollector::Collect();
}

static void xue_hua_device_info_plugin_dispose(GObject* object) {
  G_OBJECT_CLASS(xue_hua_device_info_plugin_parent_class)->dispose(object);
}

static void xue_hua_device_info_plugin_class_init(
    XueHuaDeviceInfoPluginClass* klass) {
  G_OBJECT_CLASS(klass)->dispose = xue_hua_device_info_plugin_dispose;
}

static void xue_hua_device_info_plugin_init(XueHuaDeviceInfoPlugin* /*self*/) {}

void xue_hua_device_info_plugin_register_with_registrar(
    FlPluginRegistrar* registrar) {
  XueHuaDeviceInfoPlugin* plugin = XUE_HUA_DEVICE_INFO_PLUGIN(
      g_object_new(xue_hua_device_info_plugin_get_type(), nullptr));

  static XueHuaDeviceInfoXueHuaDeviceInfoHostApiVTable vtable = {};
  vtable.get_device_info = HandleGetDeviceInfo;
  vtable.get_battery_info = HandleGetBatteryInfo;
  vtable.get_network_info = HandleGetNetworkInfo;
  vtable.get_storage_info = HandleGetStorageInfo;
  vtable.get_display_info = HandleGetDisplayInfo;

  xue_hua_device_info_xue_hua_device_info_host_api_set_method_handlers(
      fl_plugin_registrar_get_messenger(registrar), nullptr, &vtable,
      g_object_ref(plugin), g_object_unref);

  g_object_unref(plugin);
}
