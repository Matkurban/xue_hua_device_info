#include "helpers/storage_resolver.h"

#include <sys/stat.h>
#include <sys/sysmacros.h>

#include "helpers/sysfs_reader.h"

namespace xue_hua_device_info {

std::string ResolveStorageTypeFromDev(unsigned major_num, unsigned minor_num,
                                      const std::string& root) {
  if (major_num == 0) {
    return {};
  }
  const std::string base =
      root + "/sys/dev/block/" + std::to_string(major_num) + ":" +
      std::to_string(minor_num);
  std::string rotational = ReadTrimmedFile(base + "/queue/rotational");
  if (rotational.empty()) {
    if (PathExists(base + "/partition")) {
      rotational = ReadTrimmedFile(base + "/../queue/rotational");
      if (rotational.empty()) {
        const std::string parent_dev = ReadTrimmedFile(base + "/../dev");
        if (!parent_dev.empty()) {
          rotational = ReadTrimmedFile(root + "/sys/dev/block/" + parent_dev +
                                       "/queue/rotational");
        }
      }
    }
  }
  if (rotational.empty()) {
    const std::string slaves = base + "/slaves";
    for (const std::string& slave : ListDir(slaves)) {
      rotational = ReadTrimmedFile(root + "/sys/block/" + slave +
                                   "/queue/rotational");
      if (!rotational.empty()) {
        break;
      }
    }
  }
  if (rotational == "0") {
    return "ssd";
  }
  if (rotational == "1") {
    return "hdd";
  }
  return {};
}

std::string ResolveStorageType(const std::string& path,
                               const std::string& root) {
  struct stat st;
  if (stat(path.c_str(), &st) != 0) {
    return {};
  }
  return ResolveStorageTypeFromDev(major(st.st_dev), minor(st.st_dev), root);
}

}  // namespace xue_hua_device_info
