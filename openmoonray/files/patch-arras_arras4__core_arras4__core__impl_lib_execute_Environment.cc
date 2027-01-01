--- arras/arras4_core/arras4_core_impl/lib/execute/Environment.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/lib/execute/Environment.cc
@@ -4,7 +4,7 @@
 #include "Environment.h"
 #include <unistd.h>
 
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     extern char** environ;
 #endif
 
