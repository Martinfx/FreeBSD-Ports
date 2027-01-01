--- moonray/moonray_arras/mcrt_dataio/lib/share/sock/SockServerUnix.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray_arras/mcrt_dataio/lib/share/sock/SockServerUnix.cc
@@ -6,11 +6,16 @@
 #include "SockServerUnix.h"
 #include "SockServerConnection.h"
 
+#include <cstddef>              // offsetof
 #include <cstring>              // memset()
 #include <fcntl.h>              // fcntl
 #include <iostream>
 #include <sstream>
-#ifndef __APPLE__
+#if defined(__FreeBSD__)
+  #include <sys/types.h>
+  #include <sys/un.h>
+  #define UNIX_PATH_MAX SUNPATHLEN
+#elif !defined(__APPLE__)
   #include <linux/un.h>           // UNIX_PATH_MAX
 #else
   #include <sys/un.h>
@@ -124,7 +129,7 @@ SockServerUnix::baseSockBindAndListen()
     memset((void *)&un, 0x0, sizeof(un));
     un.sun_family = AF_UNIX;
     strcpy(un.sun_path, mPath.c_str());
-    size_t len = sizeof(un.sun_family) + strlen(un.sun_path);
+    size_t len = offsetof(struct sockaddr_un, sun_path) + strlen(un.sun_path);
 
     if (mPath[0] == '@') {
         un.sun_path[0] = 0x0;   // set abstruct namespace mode
