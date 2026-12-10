import 'package:material_ui/material_ui.dart';
import 'package:signal_wire/signal_wire.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';

import '../controllers/battery_page_controller.dart';
import 'widgets/info_card.dart';
import 'widgets/info_row.dart';
import 'widgets/page_state_body.dart';

class BatteryPage extends WireView<BatteryPageController> {
  const BatteryPage({super.key});

  @override
  BatteryPageController wire() => BatteryPageController();

  String _chargingLabel(BatteryChargingState state) {
    return switch (state) {
      BatteryChargingState.charging => '充电中',
      BatteryChargingState.discharging => '放电中',
      BatteryChargingState.full => '已充满',
      BatteryChargingState.notCharging => '未在充电',
      BatteryChargingState.unknown => '未知',
    };
  }

  String _healthLabel(BatteryHealthStatus status) {
    return switch (status) {
      BatteryHealthStatus.good => '良好',
      BatteryHealthStatus.fair => '一般',
      BatteryHealthStatus.poor => '较差',
      BatteryHealthStatus.overheat => '过热',
      BatteryHealthStatus.dead => '已损坏',
      BatteryHealthStatus.overVoltage => '过压',
      BatteryHealthStatus.unspecifiedFailure => '未知故障',
      BatteryHealthStatus.cold => '温度过低',
      BatteryHealthStatus.unknown => '未知',
    };
  }

  @override
  Widget build(BuildContext context) {
    final ctrl = controllerOf(context);
    return PageStateBody<BatteryInfo>(
      title: '电池状态',
      pageKeyPrefix: 'battery_page',
      dataSignal: ctrl.data,
      loadingSignal: ctrl.loading,
      errorSignal: ctrl.error,
      onRefresh: () => controllerOf(context, listen: false).refresh(),
      contentBuilder: (context, info) {
        final ratio = info.levelRatio;
        return InfoCard(
          icon: Icons.battery_charging_full,
          title: '电量与健康',
          children: [
            if (ratio != null) ...[
              ClipRRect(
                borderRadius: BorderRadius.circular(8),
                child: LinearProgressIndicator(
                  value: ratio,
                  minHeight: 10,
                ),
              ),
              const SizedBox(height: 12),
            ],
            InfoRow(
              label: '是否配备电池',
              value: info.hasBattery ? '是' : '否（无电池设备）',
            ),
            InfoRow(
              label: '当前电量',
              value: info.level == null ? null : info.formattedLevel,
            ),
            InfoRow(
              label: '充电状态',
              value: _chargingLabel(info.chargingState),
            ),
            InfoRow(
              label: '电池健康',
              value: _healthLabel(info.healthStatus),
            ),
            if (info.health != null)
              InfoRow(label: '原始健康信息', value: info.health),
          ],
        );
      },
    );
  }
}
