import 'package:material_ui/material_ui.dart';
import 'package:signal_wire/signal_wire.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';

import '../controllers/network_page_controller.dart';
import 'widgets/info_card.dart';
import 'widgets/info_row.dart';
import 'widgets/page_state_body.dart';

class NetworkPage extends WireView<NetworkPageController> {
  const NetworkPage({super.key});

  @override
  NetworkPageController wire() => NetworkPageController();

  String _connectionLabel(NetworkConnectionType type) {
    return switch (type) {
      NetworkConnectionType.wifi => 'Wi-Fi',
      NetworkConnectionType.ethernet => '以太网',
      NetworkConnectionType.cellular => '蜂窝网络',
      NetworkConnectionType.vpn => 'VPN',
      NetworkConnectionType.loopback => '本地回环',
      NetworkConnectionType.none => '无网络连接',
      NetworkConnectionType.unknown => '未知',
    };
  }

  @override
  Widget build(BuildContext context) {
    final ctrl = controllerOf(context);
    return PageStateBody<NetworkInfo>(
      title: '网络连接',
      pageKeyPrefix: 'network_page',
      dataSignal: ctrl.data,
      loadingSignal: ctrl.loading,
      errorSignal: ctrl.error,
      onRefresh: () => controllerOf(context, listen: false).refresh(),
      contentBuilder: (context, info) {
        return InfoCard(
          icon: Icons.wifi,
          title: '当前网络',
          children: [
            InfoRow(
              label: '连接状态',
              value: info.isConnected ? '已连接' : '未连接',
            ),
            InfoRow(
              label: '连接方式',
              value: _connectionLabel(info.connectionType),
            ),
            InfoRow(label: 'IP 地址', value: info.ipAddress),
            InfoRow(label: '网卡名称', value: info.interfaceName),
            InfoRow(label: 'MAC 地址', value: info.macAddress),
          ],
        );
      },
    );
  }
}
