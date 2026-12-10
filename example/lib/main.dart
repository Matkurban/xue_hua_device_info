import 'package:material_ui/material_ui.dart';

import 'router/app_router.dart';

void main() {
  runApp(const DeviceInfoExampleApp());
}

class DeviceInfoExampleApp extends StatefulWidget {
  const DeviceInfoExampleApp({super.key});

  @override
  State<DeviceInfoExampleApp> createState() => _DeviceInfoExampleAppState();
}

class _DeviceInfoExampleAppState extends State<DeviceInfoExampleApp> {
  late final _router = createAppRouter();

  @override
  Widget build(BuildContext context) {
    return MaterialApp.router(
      title: '设备信息示例',
      debugShowCheckedModeBanner: false,
      theme: ThemeData(
        colorScheme: ColorScheme.fromSeed(seedColor: Colors.blue),
        useMaterial3: true,
      ),
      darkTheme: ThemeData(
        colorScheme: ColorScheme.fromSeed(
          seedColor: Colors.blue,
          brightness: Brightness.dark,
        ),
        useMaterial3: true,
      ),
      routerConfig: _router,
    );
  }
}
