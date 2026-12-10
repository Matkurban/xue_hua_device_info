#include "helpers/sysfs_reader.h"

#include <dirent.h>
#include <sys/stat.h>

#include <algorithm>
#include <fstream>
#include <sstream>

namespace xue_hua_device_info {

std::string Trim(const std::string& value) {
  const char* ws = " \t\r\n";
  const size_t begin = value.find_first_not_of(ws);
  if (begin == std::string::npos) {
    return {};
  }
  const size_t end = value.find_last_not_of(ws);
  return value.substr(begin, end - begin + 1);
}

std::string ReadWholeFile(const std::string& path) {
  std::ifstream input(path);
  if (!input.is_open()) {
    return {};
  }
  std::stringstream buffer;
  buffer << input.rdbuf();
  return buffer.str();
}

std::string ReadTrimmedFile(const std::string& path) {
  std::string value = Trim(ReadWholeFile(path));
  if (value == "None" || value == "To be filled by O.E.M." ||
      value == "Default string" || value == "System Serial Number") {
    return {};
  }
  return value;
}

bool PathExists(const std::string& path) {
  struct stat st;
  return stat(path.c_str(), &st) == 0;
}

std::vector<std::string> ListDir(const std::string& path) {
  std::vector<std::string> names;
  DIR* dir = opendir(path.c_str());
  if (dir == nullptr) {
    return names;
  }
  while (struct dirent* entry = readdir(dir)) {
    std::string name = entry->d_name;
    if (name != "." && name != "..") {
      names.push_back(name);
    }
  }
  closedir(dir);
  std::sort(names.begin(), names.end());
  return names;
}

bool IsUsableId(const std::string& id) {
  if (id.empty() || id == "uninitialized") {
    return false;
  }
  bool all_zero = true;
  bool all_f = true;
  for (char ch : id) {
    if (ch == '-') continue;
    if (ch != '0') all_zero = false;
    if (ch != 'f' && ch != 'F') all_f = false;
  }
  return !all_zero && !all_f;
}

std::string ResolveDeviceId(const std::string& root) {
  static const char* const kSources[] = {
      "/sys/class/dmi/id/product_uuid",
      "/etc/machine-id",
      "/var/lib/dbus/machine-id",
  };
  for (const char* source : kSources) {
    std::string id = ReadTrimmedFile(root + source);
    if (IsUsableId(id)) {
      return id;
    }
  }
  return {};
}

}  // namespace xue_hua_device_info
