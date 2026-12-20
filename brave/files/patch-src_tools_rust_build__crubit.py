--- src/tools/rust/build_crubit.py.orig	2026-12-13 22:48:31 UTC
+++ src/tools/rust/build_crubit.py
@@ -118,7 +118,7 @@ CMAKE_STAMP_FILENAME = 'build_crubit_sta
 
 IS_WIN = sys.platform == 'win32'
 IS_MAC = sys.platform == 'darwin'
-IS_LINUX = sys.platform.startswith('linux')
+IS_LINUX = sys.platform.startswith(("linux", "openbsd", "freebsd"))
 
 
 def GetCrubitCxxFlags():
