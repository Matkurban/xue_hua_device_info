import 'package:material_ui/material_ui.dart';
import 'package:signal_wire/signal_wire.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';

import '../controllers/device_page_controller.dart';
import 'widgets/info_card.dart';
import 'widgets/info_row.dart';
import 'widgets/page_state_body.dart';

class DevicePage extends WireView<DevicePageController> {
  const DevicePage({super.key});

  @override
  DevicePageController wire() => DevicePageController();

  @override
  Widget build(BuildContext context) {
    final ctrl = controllerOf(context);
    return PageStateBody<DeviceInfo>(
      title: '设备信息',
      pageKeyPrefix: 'device_page',
      dataSignal: ctrl.data,
      loadingSignal: ctrl.loading,
      errorSignal: ctrl.error,
      onRefresh: () => controllerOf(context, listen: false).refresh(),
      contentBuilder: (context, info) {
        return Column(
          children: [
            InfoCard(
              icon: Icons.devices,
              title: '基础标识',
              children: [
                InfoRow(label: '设备名称', value: info.name),
                InfoRow(label: '制造商', value: info.manufacturer),
                InfoRow(label: '设备型号', value: info.model),
                InfoRow(label: '设备标识', value: info.deviceId),
                InfoRow(label: '序列号', value: info.serial),
              ],
            ),
            const SizedBox(height: 12),
            InfoCard(
              icon: Icons.memory,
              title: '系统与架构',
              children: [
                InfoRow(label: '操作系统', value: info.operatingSystem),
                InfoRow(label: '系统版本', value: info.osVersion),
                InfoRow(label: '处理器架构', value: info.architecture),
              ],
            ),
          ],
        );
      },
    );
  }
}
