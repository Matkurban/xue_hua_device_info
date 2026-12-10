#include "collectors/storage_info_collector.h"

#include <sys/statvfs.h>

#include <cstdint>
#include <string>

#include "helpers/storage_resolver.h"

namespace xue_hua_device_info {

namespace {

const gchar* NullOrCString(const std::string& value) {
  return value.empty() ? nullptr : value.c_str();
}

}  // namespace

XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetStorageInfoResponse*
StorageInfoCollector::Collect() {
  struct statvfs stat = {};
  int64_t total = 0;
  int64_t free_bytes = 0;
  if (statvfs("/", &stat) == 0) {
    total = static_cast<int64_t>(stat.f_blocks) *
            static_cast<int64_t>(stat.f_frsize);
    free_bytes = static_cast<int64_t>(stat.f_bavail) *
                 static_cast<int64_t>(stat.f_frsize);
  }
  const std::string storage_type = ResolveStorageType("/");
  XueHuaDeviceInfoWireStorageMediumType medium_type =
      XUE_HUA_DEVICE_INFO_WIRE_STORAGE_MEDIUM_TYPE_UNKNOWN;
  if (storage_type == "ssd") {
    medium_type = XUE_HUA_DEVICE_INFO_WIRE_STORAGE_MEDIUM_TYPE_SSD;
  } else if (storage_type == "hdd") {
    medium_type = XUE_HUA_DEVICE_INFO_WIRE_STORAGE_MEDIUM_TYPE_HDD;
  }

  g_autoptr(XueHuaDeviceInfoWireStorageInfo) info =
      xue_hua_device_info_wire_storage_info_new(
          total, free_bytes, medium_type, NullOrCString(storage_type));
  return xue_hua_device_info_xue_hua_device_info_host_api_get_storage_info_response_new(
      info);
}

}  // namespace xue_hua_device_info
