#include "helpers/network_selector.h"

#include <cstdlib>
#include <limits>
#include <sstream>

#include "helpers/sysfs_reader.h"

namespace xue_hua_device_info {

namespace {

bool StartsWith(const std::string& value, const char* prefix) {
  return value.rfind(prefix, 0) == 0;
}

bool IsVirtualName(const std::string& name) {
  static const char* const kPrefixes[] = {
      "docker", "veth", "br-", "br0", "virbr", "vmnet", "vboxnet", "tun",
      "tap",    "wg",   "tailscale", "zt", "lxc", "lxd", "cni", "flannel",
      "cali",   "dummy", "ifb", "macvtap", "podman", "vnet"};
  for (const char* prefix : kPrefixes) {
    if (StartsWith(name, prefix)) {
      return true;
    }
  }
  return false;
}

}  // namespace

bool IsUsableIpv4(const std::string& ipv4) {
  if (ipv4.empty()) {
    return false;
  }
  if (StartsWith(ipv4, "127.") || StartsWith(ipv4, "169.254.")) {
    return false;
  }
  if (StartsWith(ipv4, "198.18.") || StartsWith(ipv4, "198.19.")) {
    return false;
  }
  return true;
}

InterfaceKind ClassifyInterface(const std::string& name,
                                const std::string& root) {
  const std::string dir = root + "/sys/class/net/" + name;
  if (PathExists(dir + "/wireless") || PathExists(dir + "/phy80211")) {
    return InterfaceKind::kWifi;
  }
  // Bonding masters carry traffic for real NICs; treat as ethernet.
  if (PathExists(dir + "/bonding") || StartsWith(name, "bond")) {
    return InterfaceKind::kEthernet;
  }
  if (PathExists(dir + "/bridge") || PathExists(dir + "/tun_flags") ||
      IsVirtualName(name)) {
    return InterfaceKind::kVirtual;
  }
  if (StartsWith(name, "wl")) {
    return InterfaceKind::kWifi;
  }
  if (StartsWith(name, "eth") || StartsWith(name, "en") ||
      StartsWith(name, "eno") || StartsWith(name, "ens") ||
      StartsWith(name, "enp")) {
    return InterfaceKind::kEthernet;
  }
  return InterfaceKind::kOther;
}

std::string ParseDefaultRouteInterface(const std::string& proc_net_route) {
  std::istringstream lines(proc_net_route);
  std::string line;
  std::getline(lines, line);  // header
  std::string best;
  long best_metric = -1;
  while (std::getline(lines, line)) {
    std::istringstream fields(line);
    std::string iface, destination, gateway, flags, refcnt, use, metric, mask;
    if (!(fields >> iface >> destination >> gateway >> flags >> refcnt >> use >>
          metric >> mask)) {
      continue;
    }
    if (destination != "00000000" || mask != "00000000") {
      continue;
    }
    const long flag_bits = std::strtol(flags.c_str(), nullptr, 16);
    if ((flag_bits & 0x1) == 0) {  // RTF_UP
      continue;
    }
    const long m = std::strtol(metric.c_str(), nullptr, 10);
    if (best_metric < 0 || m < best_metric) {
      best_metric = m;
      best = iface;
    }
  }
  return best;
}

NetworkSelection SelectNetwork(const std::vector<NetworkCandidate>& candidates,
                               const std::string& default_route_iface,
                               const std::string& root) {
  const NetworkCandidate* best = nullptr;
  int best_score = std::numeric_limits<int>::min();
  InterfaceKind best_kind = InterfaceKind::kOther;
  for (const NetworkCandidate& c : candidates) {
    if (!c.is_up || c.is_loopback || c.name == "lo" || !IsUsableIpv4(c.ipv4)) {
      continue;
    }
    const InterfaceKind kind = ClassifyInterface(c.name, root);
    const bool physical = kind != InterfaceKind::kVirtual;
    const bool is_default = !default_route_iface.empty() &&
                            c.name == default_route_iface;
    int score = 0;
    if (physical) score += 8;
    if (is_default) score += 4;
    if (kind == InterfaceKind::kWifi || kind == InterfaceKind::kEthernet) {
      score += 1;
    }
    if (score > best_score) {  // first wins on ties (stable order)
      best_score = score;
      best = &c;
      best_kind = kind;
    }
  }
  NetworkSelection result;
  if (best == nullptr) {
    return result;
  }
  result.found = true;
  result.name = best->name;
  result.ipv4 = best->ipv4;
  const std::string mac =
      ReadTrimmedFile(root + "/sys/class/net/" + best->name + "/address");
  if (mac != "00:00:00:00:00:00") {
    result.mac = mac;
  }
  switch (best_kind) {
    case InterfaceKind::kWifi:
      result.type = "wifi";
      break;
    case InterfaceKind::kEthernet:
      result.type = "ethernet";
      break;
    default:
      result.type = "unknown";
      break;
  }
  return result;
}

}  // namespace xue_hua_device_info
