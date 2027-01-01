--- arras/arras4_core/arras4_core_impl/cmd/msgPlay/main.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/cmd/msgPlay/main.cc
@@ -20,7 +20,7 @@
 #include <algorithm>
 #include <fstream>
 
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     #define stat64 stat
 #endif
 
