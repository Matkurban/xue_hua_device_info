import 'package:material_ui/material_ui.dart';
import 'package:signal_wire/signal_wire.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';

import '../controllers/storage_page_controller.dart';
import 'widgets/info_card.dart';
import 'widgets/info_row.dart';
import 'widgets/page_state_body.dart';

class StoragePage extends WireView<StoragePageController> {
  const StoragePage({super.key});

  @override
  StoragePageController wire() => StoragePageController();

  String _formatBytes(int bytes) {
    if (bytes <= 0) return '0 B';
    const units = ['B', 'KB', 'MB', 'GB', 'TB'];
    var value = bytes.toDouble();
    var index = 0;
    while (value >= 1024 && index < units.length - 1) {
      value /= 1024;
      index++;
    }
    return '${value.toStringAsFixed(index == 0 ? 0 : 2)} ${units[index]}';
  }

  String _mediumLabel(StorageMediumType type) {
    return switch (type) {
      StorageMediumType.ssd => '固态硬盘 (SSD)',
      StorageMediumType.hdd => '机械硬盘 (HDD)',
      StorageMediumType.nvme => 'NVMe 固态硬盘',
      StorageMediumType.internal => '机身内置存储',
      StorageMediumType.virtual => '虚拟磁盘',
      StorageMediumType.unknown => '未知',
    };
  }

  @override
  Widget build(BuildContext context) {
    final ctrl = controllerOf(context);
    return PageStateBody<StorageInfo>(
      title: '存储空间',
      pageKeyPrefix: 'storage_page',
      dataSignal: ctrl.data,
      loadingSignal: ctrl.loading,
      errorSignal: ctrl.error,
      onRefresh: () => controllerOf(context, listen: false).refresh(),
      contentBuilder: (context, info) {
        final theme = Theme.of(context);
        return InfoCard(
          icon: Icons.storage,
          title: '容量概览',
          children: [
            ClipRRect(
              borderRadius: BorderRadius.circular(8),
              child: LinearProgressIndicator(
                value: info.usageRatio,
                minHeight: 10,
              ),
            ),
            const SizedBox(height: 8),
            Text(
              '已使用 ${info.usedPercentage.toStringAsFixed(1)}%',
              style: theme.textTheme.bodySmall?.copyWith(
                color: theme.colorScheme.onSurfaceVariant,
              ),
            ),
            const SizedBox(height: 8),
            InfoRow(label: '总容量', value: _formatBytes(info.totalBytes)),
            InfoRow(label: '已用空间', value: _formatBytes(info.usedBytes)),
            InfoRow(label: '可用空间', value: _formatBytes(info.freeBytes)),
            InfoRow(label: '介质类型', value: _mediumLabel(info.mediumType)),
          ],
        );
      },
    );
  }
}
