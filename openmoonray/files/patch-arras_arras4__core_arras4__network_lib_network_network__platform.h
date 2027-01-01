--- arras/arras4_core/arras4_network/lib/network/network_platform.h.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_network/lib/network/network_platform.h
@@ -44,4 +44,10 @@
     #define UNIX_PATH_MAX 1024
 #endif
 
+#ifdef __FreeBSD__
+    #include <sys/types.h>
+    #include <sys/un.h>
+    #define UNIX_PATH_MAX SUNPATHLEN
+#endif
+
 #endif
