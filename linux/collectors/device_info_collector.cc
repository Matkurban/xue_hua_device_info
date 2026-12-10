#include "collectors/device_info_collector.h"

#include <sys/utsname.h>
#include <unistd.h>

#include <string>

#include "helpers/sysfs_reader.h"

namespace xue_hua_device_info {

namespace {

const gchar* NullOrCString(const std::string& value) {
  return value.empty() ? nullptr : value.c_str();
}

}  // namespace

XueHuaDeviceInfoXueHuaDeviceInfoHostApiGetDeviceInfoResponse*
DeviceInfoCollector::Collect() {
  const std::string uuid = ResolveDeviceId();
  const std::string manufacturer =
      ReadTrimmedFile("/sys/class/dmi/id/sys_vendor");
  const std::string model = ReadTrimmedFile("/sys/class/dmi/id/product_name");
  const std::string serial =
      ReadTrimmedFile("/sys/class/dmi/id/product_serial");
  char hostname[256] = {};
  std::string name;
  if (gethostname(hostname, sizeof(hostname)) == 0) {
    hostname[sizeof(hostname) - 1] = '\0';
    name = hostname;
  }

  struct utsname uts = {};
  std::string os_version;
  std::string arch;
  if (uname(&uts) == 0) {
    os_version = uts.release;
    arch = uts.machine;
  }

  g_autoptr(XueHuaDeviceInfoWireDeviceInfo) info =
      xue_hua_device_info_wire_device_info_new(
          NullOrCString(uuid), NullOrCString(manufacturer),
          NullOrCString(model), NullOrCString(serial), NullOrCString(name),
          "linux", NullOrCString(os_version), NullOrCString(arch));
  return xue_hua_device_info_xue_hua_device_info_host_api_get_device_info_response_new(
      info);
}

}  // namespace xue_hua_device_info
