import 'package:material_ui/material_ui.dart';
import 'package:signal_wire/signal_wire.dart';

class PageStateBody<T> extends StatelessWidget {
  const PageStateBody({
    super.key,
    required this.title,
    required this.pageKeyPrefix,
    required this.dataSignal,
    required this.loadingSignal,
    required this.errorSignal,
    required this.onRefresh,
    required this.contentBuilder,
  });

  final String title;
  final String pageKeyPrefix;
  final FlutterSignal<T?> dataSignal;
  final FlutterSignal<bool> loadingSignal;
  final FlutterSignal<String?> errorSignal;
  final VoidCallback onRefresh;
  final Widget Function(BuildContext context, T data) contentBuilder;

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final colorScheme = theme.colorScheme;

    return Scaffold(
      appBar: AppBar(
        title: Text(title, key: Key('${pageKeyPrefix}_title')),
        actions: [
          SignalBuilder(
            builder: (context) {
              final isLoading = loadingSignal.value;
              return Padding(
                padding: const EdgeInsets.only(right: 12),
                child: FilledButton.tonalIcon(
                  key: Key('${pageKeyPrefix}_refresh_button'),
                  onPressed: isLoading ? null : onRefresh,
                  icon: isLoading
                      ? const SizedBox(
                          width: 16,
                          height: 16,
                          child: CircularProgressIndicator(strokeWidth: 2),
                        )
                      : const Icon(Icons.refresh, size: 18),
                  label: const Text('刷新'),
                ),
              );
            },
          ),
        ],
      ),
      body: SignalBuilder(
        builder: (context) {
          final isLoading = loadingSignal.value;
          final errorMessage = errorSignal.value;
          final data = dataSignal.value;

          if (isLoading && data == null) {
            return const Center(
              child: Column(
                mainAxisSize: MainAxisSize.min,
                children: [
                  CircularProgressIndicator(),
                  SizedBox(height: 12),
                  Text('正在读取系统信息...'),
                ],
              ),
            );
          }

          if (errorMessage != null && data == null) {
            return Center(
              child: Padding(
                padding: const EdgeInsets.all(24),
                child: Column(
                  mainAxisSize: MainAxisSize.min,
                  children: [
                    Icon(
                      Icons.error_outline,
                      size: 40,
                      color: colorScheme.error,
                    ),
                    const SizedBox(height: 12),
                    Text(
                      '读取失败',
                      style: theme.textTheme.titleMedium,
                    ),
                    const SizedBox(height: 6),
                    Text(
                      errorMessage,
                      textAlign: TextAlign.center,
                      style: theme.textTheme.bodySmall?.copyWith(
                        color: colorScheme.onSurfaceVariant,
                      ),
                    ),
                    const SizedBox(height: 16),
                    FilledButton.icon(
                      onPressed: onRefresh,
                      icon: const Icon(Icons.refresh),
                      label: const Text('重试'),
                    ),
                  ],
                ),
              ),
            );
          }

          if (data == null) {
            return Center(
              child: FilledButton.icon(
                onPressed: onRefresh,
                icon: const Icon(Icons.refresh),
                label: const Text('重新获取'),
              ),
            );
          }

          return ListView(
            key: Key('${pageKeyPrefix}_content'),
            padding: const EdgeInsets.all(16),
            children: [
              if (errorMessage != null)
                Padding(
                  padding: const EdgeInsets.only(bottom: 12),
                  child: MaterialBanner(
                    content: Text('上次刷新失败：$errorMessage'),
                    actions: [
                      TextButton(
                        onPressed: onRefresh,
                        child: const Text('重试'),
                      ),
                    ],
                  ),
                ),
              contentBuilder(context, data),
            ],
          );
        },
      ),
    );
  }
}
