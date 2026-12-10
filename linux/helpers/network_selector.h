#ifndef XUE_HUA_DEVICE_INFO_HELPERS_NETWORK_SELECTOR_H_
#define XUE_HUA_DEVICE_INFO_HELPERS_NETWORK_SELECTOR_H_

#include <string>
#include <vector>

#include "models/interface_kind.h"
#include "models/network_candidate.h"
#include "models/network_selection.h"

namespace xue_hua_device_info {

// True when `ipv4` is non-empty and not loopback (127.*), link-local
// (169.254.*), or proxy fake-IP (198.18.0.0/15).
bool IsUsableIpv4(const std::string& ipv4);

// Classifies an interface using <root>/sys/class/net/<name>/{wireless,device,
// bridge,tun_flags,...} and well-known name prefixes.
InterfaceKind ClassifyInterface(const std::string& name,
                                const std::string& root = "");

// Returns the interface name of the default IPv4 route (lowest metric) from
// the content of /proc/net/route, or "".
std::string ParseDefaultRouteInterface(const std::string& proc_net_route);

// Picks ONE interface (up, non-loopback, has usable IPv4) and derives
// ip/mac/type from it.
NetworkSelection SelectNetwork(const std::vector<NetworkCandidate>& candidates,
                               const std::string& default_route_iface,
                               const std::string& root = "");

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_HELPERS_NETWORK_SELECTOR_H_
