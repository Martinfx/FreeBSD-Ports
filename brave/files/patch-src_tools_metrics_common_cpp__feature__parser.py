--- src/tools/metrics/common/cpp_feature_parser.py.orig	2026-12-16 21:20:48 UTC
+++ src/tools/metrics/common/cpp_feature_parser.py
@@ -61,6 +61,8 @@ PLATFORM_TO_CONDITION = {
   'windows': 'IS_WIN',
   'mac': 'IS_MAC',
   'linux': 'IS_LINUX',
+  'openbsd': 'IS_LINUX',
+  'freebsd': 'IS_LINUX',
   'chromeos': 'IS_CHROMEOS',
   'android': 'IS_ANDROID',
   'android_webview': 'IS_ANDROID',
