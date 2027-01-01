--- arras/arras4_core/arras4_core_impl/lib/shared_impl/Platform_Linux.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/lib/shared_impl/Platform_Linux.cc
@@ -3,6 +3,7 @@
 
 #include "Platform.h"
 #include <stdio.h>
+#include <stdlib.h>
 #include <string.h>
 #include <sys/utsname.h>
 
@@ -34,7 +35,7 @@ getPlatformInfo(PlatformInfo& aInfo)
         // use simple pipe stream to get OS distribution info
         const int buff_size = 1024;
         char buff[buff_size] = {0};
-#ifndef PLATFORM_APPLE
+#if !defined(PLATFORM_APPLE) && !defined(__FreeBSD__)
         FILE *fp = popen("lsb_release -a", "r");
         int index = 0;
         if (fp != nullptr) {
