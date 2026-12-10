#include "collectors/display_info_collector.h"

#include <gtk/gtk.h>

namespace xue_hua_device_info {

namespace {

GdkMonitor* PickMonitor(GdkDisplay* display) {
  if (display == nullptr) {
    return nullptr;
  }
  GdkMonitor* monitor = gdk_display_get_primary_monitor(display);
  if (monitor == nullptr && gdk_display_get_n_monitors(display) > 0) {
    monitor = gdk_display_get_monitor(display, 0);
  }
  return monitor;
}

}  // namespace

XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetDisplayInfoResponse*
DisplayInfoCollector::Collect() {
  gint64 width = 0;
  gint64 height = 0;
  gdouble scale = 1.0;
  gdouble refresh = 0.0;

  GdkMonitor* monitor = PickMonitor(gdk_display_get_default());
  if (monitor != nullptr) {
    GdkRectangle geometry = {};
    gdk_monitor_get_geometry(monitor, &geometry);
    const int factor = gdk_monitor_get_scale_factor(monitor);
    scale = factor > 0 ? static_cast<gdouble>(factor) : 1.0;
    width = static_cast<gint64>(geometry.width * scale);
    height = static_cast<gint64>(geometry.height * scale);
    const int refresh_mhz = gdk_monitor_get_refresh_rate(monitor);
    if (refresh_mhz > 0) {
      refresh = refresh_mhz / 1000.0;
    }
  }

  gdouble* refresh_ptr = refresh > 0.0 ? &refresh : nullptr;
  g_autoptr(XueHuaDeviceInfoWireDisplayInfo) info =
      xue_hua_device_info_wire_display_info_new(width, height, scale,
                                                refresh_ptr);
  return xue_hua_device_info_xue_hua_device_info_host_api_get_display_info_response_new(
      info);
}

}  // namespace xue_hua_device_info
