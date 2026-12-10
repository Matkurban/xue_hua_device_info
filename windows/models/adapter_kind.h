#ifndef XUE_HUA_DEVICE_INFO_MODELS_ADAPTER_KIND_H_
#define XUE_HUA_DEVICE_INFO_MODELS_ADAPTER_KIND_H_

namespace xue_hua_device_info {

// Logical classification of a Windows network adapter.
enum class AdapterKind { kWifi, kEthernet, kVirtual, kOther };

}  // namespace xue_hua_device_info

#endif  // XUE_HUA_DEVICE_INFO_MODELS_ADAPTER_KIND_H_
