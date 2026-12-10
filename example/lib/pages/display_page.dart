import 'package:material_ui/material_ui.dart';
import 'package:signal_wire/signal_wire.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';

import '../controllers/display_page_controller.dart';
import 'widgets/info_card.dart';
import 'widgets/info_row.dart';
import 'widgets/page_state_body.dart';

class DisplayPage extends WireView<DisplayPageController> {
  const DisplayPage({super.key});

  @override
  DisplayPageController wire() => DisplayPageController();

  @override
  Widget build(BuildContext context) {
    final ctrl = controllerOf(context);
    return PageStateBody<DisplayInfo>(
      title: '屏幕参数',
      pageKeyPrefix: 'display_page',
      dataSignal: ctrl.data,
      loadingSignal: ctrl.loading,
      errorSignal: ctrl.error,
      onRefresh: () => controllerOf(context, listen: false).refresh(),
      contentBuilder: (context, info) {
        final refreshText = info.refreshRate == null
            ? null
            : '${info.refreshRate!.toStringAsFixed(1)} Hz'
                  '${info.isHighRefreshRate ? '（高刷新率）' : ''}';

        return InfoCard(
          icon: Icons.monitor,
          title: '主显示器规格',
          children: [
            InfoRow(label: '物理分辨率', value: info.physicalResolution),
            InfoRow(label: '逻辑分辨率', value: info.logicalResolution),
            InfoRow(
              label: '缩放比例',
              value: '${info.scaleFactor.toStringAsFixed(2)}x',
            ),
            InfoRow(label: '刷新率', value: refreshText),
          ],
        );
      },
    );
  }
}
