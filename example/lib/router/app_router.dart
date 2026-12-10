import 'package:material_ui/material_ui.dart';
import 'package:xue_hua_adaptive_sliding_layout/xue_hua_adaptive_sliding_layout.dart';

import '../pages/battery_page.dart';
import '../pages/device_page.dart';
import '../pages/display_page.dart';
import '../pages/network_page.dart';
import '../pages/storage_page.dart';

class _NavItem {
  const _NavItem({
    required this.label,
    required this.icon,
    required this.selectedIcon,
  });

  final String label;
  final IconData icon;
  final IconData selectedIcon;
}

const List<_NavItem> _navItems = [
  _NavItem(
    label: '设备',
    icon: Icons.devices_outlined,
    selectedIcon: Icons.devices,
  ),
  _NavItem(
    label: '电池',
    icon: Icons.battery_std_outlined,
    selectedIcon: Icons.battery_full,
  ),
  _NavItem(
    label: '网络',
    icon: Icons.wifi_outlined,
    selectedIcon: Icons.wifi,
  ),
  _NavItem(
    label: '存储',
    icon: Icons.storage_outlined,
    selectedIcon: Icons.storage,
  ),
  _NavItem(
    label: '屏幕',
    icon: Icons.monitor_outlined,
    selectedIcon: Icons.monitor,
  ),
];

class _AdaptiveShellScaffold extends StatelessWidget {
  const _AdaptiveShellScaffold({
    required this.shell,
    required this.child,
  });

  final AdaptiveShellState shell;
  final Widget child;

  @override
  Widget build(BuildContext context) {
    if (shell.isCompact) {
      return Scaffold(
        body: child,
        bottomNavigationBar: NavigationBar(
          selectedIndex: shell.currentIndex,
          onDestinationSelected: (index) {
            shell.goBranch(
              index,
              initialLocation: index == shell.currentIndex,
            );
          },
          destinations: [
            for (final item in _navItems)
              NavigationDestination(
                icon: Icon(item.icon),
                selectedIcon: Icon(item.selectedIcon),
                label: item.label,
              ),
          ],
        ),
      );
    }

    return Scaffold(
      body: Row(
        children: [
          NavigationRail(
            extended: shell.isExpanded,
            selectedIndex: shell.currentIndex,
            onDestinationSelected: (index) {
              shell.goBranch(
                index,
                initialLocation: index == shell.currentIndex,
              );
            },
            labelType: shell.isExpanded
                ? NavigationRailLabelType.none
                : NavigationRailLabelType.all,
            destinations: [
              for (final item in _navItems)
                NavigationRailDestination(
                  icon: Icon(item.icon),
                  selectedIcon: Icon(item.selectedIcon),
                  label: Text(item.label),
                ),
            ],
          ),
          const VerticalDivider(width: 1, thickness: 1),
          Expanded(child: child),
        ],
      ),
    );
  }
}

class _ModuleDetailPlaceholder extends StatelessWidget {
  const _ModuleDetailPlaceholder();

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    return Center(
      child: Padding(
        padding: const EdgeInsets.all(24),
        child: Column(
          mainAxisSize: MainAxisSize.min,
          children: [
            Icon(
              Icons.perm_device_information_outlined,
              size: 48,
              color: theme.colorScheme.primary.withValues(alpha: 0.65),
            ),
            const SizedBox(height: 12),
            Text(
              '设备信息示例',
              style: theme.textTheme.titleMedium?.copyWith(
                fontWeight: FontWeight.w600,
              ),
            ),
            const SizedBox(height: 6),
            Text(
              '在左侧切换「设备 / 电池 / 网络 / 存储 / 屏幕」查看各项系统指标。',
              textAlign: TextAlign.center,
              style: theme.textTheme.bodyMedium?.copyWith(
                color: theme.colorScheme.onSurfaceVariant,
              ),
            ),
          ],
        ),
      ),
    );
  }
}

AdaptiveRouter createAppRouter() {
  return AdaptiveRouter(
    initialLocation: '/device',
    errorBuilder: (context, state) => Scaffold(
      body: Center(
        child: Text('未找到页面：${state.uri}'),
      ),
    ),
    routes: [
      AdaptiveShellRoute(
        showBreadcrumbs: false,
        placeholder: (_) => const _ModuleDetailPlaceholder(),
        builder: (context, shell, child) => _AdaptiveShellScaffold(
          shell: shell,
          child: child,
        ),
        branches: [
          AdaptiveBranch(
            routes: [
              AdaptiveRoute(
                path: '/device',
                title: (_) => '设备信息',
                builder: (context, state) => const DevicePage(),
              ),
            ],
          ),
          AdaptiveBranch(
            routes: [
              AdaptiveRoute(
                path: '/battery',
                title: (_) => '电池状态',
                builder: (context, state) => const BatteryPage(),
              ),
            ],
          ),
          AdaptiveBranch(
            routes: [
              AdaptiveRoute(
                path: '/network',
                title: (_) => '网络连接',
                builder: (context, state) => const NetworkPage(),
              ),
            ],
          ),
          AdaptiveBranch(
            routes: [
              AdaptiveRoute(
                path: '/storage',
                title: (_) => '存储空间',
                builder: (context, state) => const StoragePage(),
              ),
            ],
          ),
          AdaptiveBranch(
            routes: [
              AdaptiveRoute(
                path: '/display',
                title: (_) => '屏幕参数',
                builder: (context, state) => const DisplayPage(),
              ),
            ],
          ),
        ],
      ),
    ],
  );
}
