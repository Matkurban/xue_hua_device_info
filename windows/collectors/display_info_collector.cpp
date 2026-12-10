#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

#include "collectors/display_info_collector.h"

namespace xue_hua_device_info {

ErrorOr<WireDisplayInfo> DisplayInfoCollector::Collect() const {
  DEVMODEW mode = {};
  mode.dmSize = sizeof(mode);
  const bool has_mode =
      EnumDisplaySettingsW(nullptr, ENUM_CURRENT_SETTINGS, &mode) != FALSE;

  const int64_t width =
      (has_mode && mode.dmPelsWidth > 0)
          ? static_cast<int64_t>(mode.dmPelsWidth)
          : static_cast<int64_t>(GetSystemMetrics(SM_CXSCREEN));
  const int64_t height =
      (has_mode && mode.dmPelsHeight > 0)
          ? static_cast<int64_t>(mode.dmPelsHeight)
          : static_cast<int64_t>(GetSystemMetrics(SM_CYSCREEN));

  double scale = 1.0;
  HDC hdc = GetDC(nullptr);
  if (hdc != nullptr) {
    const int dpi = GetDeviceCaps(hdc, LOGPIXELSX);
    if (dpi > 0) {
      scale = static_cast<double>(dpi) / 96.0;
    }
    ReleaseDC(nullptr, hdc);
  }

  WireDisplayInfo info(width, height, scale);
  if (has_mode && mode.dmDisplayFrequency > 1) {
    info.set_refresh_rate(static_cast<double>(mode.dmDisplayFrequency));
  }
  return info;
}

}  // namespace xue_hua_device_info
