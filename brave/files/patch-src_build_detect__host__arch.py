--- src/build/detect_host_arch.py.orig	2026-12-13 22:48:31 UTC
+++ src/build/detect_host_arch.py
@@ -22,6 +22,8 @@ def HostArch():
         host_arch = 'arm'
     elif host_arch.startswith('aarch64'):
         host_arch = 'arm64'
+    elif host_arch.startswith('arm64'):
+        host_arch = 'arm64'
     elif host_arch.startswith('mips64'):
         host_arch = 'mips64'
     elif host_arch.startswith('mips'):
