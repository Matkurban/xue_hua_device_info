import 'package:signal_wire/signal_wire.dart';
import 'package:xue_hua_device_info/xue_hua_device_info.dart';

class DisplayPageController extends WireController {
  late final FlutterSignal<DisplayInfo?> data;
  late final FlutterSignal<bool> loading;
  late final FlutterSignal<String?> error;
  late final FlutterComputed<bool> hasData;

  @override
  void onInit() {
    super.onInit();
    data = createSignal<DisplayInfo?>(null);
    loading = createSignal<bool>(false);
    error = createSignal<String?>(null);
    hasData = createComputed<bool>(() => data.value != null);
    refresh();
  }

  Future<void> refresh() async {
    if (loading.value) return;
    loading.value = true;
    error.value = null;
    try {
      final result = await XueHuaDeviceInfo.getDisplayInfo();
      if (isClosed) return;
      data.value = result;
    } catch (e) {
      if (isClosed) return;
      error.value = e.toString();
    } finally {
      if (!isClosed) {
        loading.value = false;
      }
    }
  }
}
