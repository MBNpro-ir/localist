import 'dart:io';
import 'dart:ui';

import 'package:flutter/services.dart';
import 'package:flutter_test/flutter_test.dart';
import 'package:localist/main.dart' as localist;
import 'package:shared_preferences/shared_preferences.dart';

void main() {
  testWidgets('Windows opens first-run onboarding when appearance calls fail', (
    tester,
  ) async {
    tester.binding.platformDispatcher.localeTestValue = const Locale('en');
    addTearDown(tester.binding.platformDispatcher.clearLocaleTestValue);
    SharedPreferences.setMockInitialValues({});
    final messenger =
        TestDefaultBinaryMessengerBinding.instance.defaultBinaryMessenger;
    const windowChannel = MethodChannel('window_manager');
    const appearanceChannel = MethodChannel('com.prs.localist.vpn');
    for (final channel in [windowChannel, appearanceChannel]) {
      messenger.setMockMethodCallHandler(channel, (call) async {
        throw PlatformException(code: 'appearance-unavailable');
      });
      addTearDown(() => messenger.setMockMethodCallHandler(channel, null));
    }

    await tester.runAsync(() => localist.main([]));
    await tester.pump();
    expect(find.text('Choose Localist language'), findsOneWidget);
    expect(find.textContaining('WIN-APP-INIT'), findsNothing);
  }, skip: !Platform.isWindows);
}
