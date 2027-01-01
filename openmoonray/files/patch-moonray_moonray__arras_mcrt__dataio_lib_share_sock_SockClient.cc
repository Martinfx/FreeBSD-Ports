--- moonray/moonray_arras/mcrt_dataio/lib/share/sock/SockClient.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray_arras/mcrt_dataio/lib/share/sock/SockClient.cc
@@ -9,16 +9,18 @@
 #include <scene_rdl2/common/grid_util/SockUtil.h>
 
 #include <chrono>
+#include <cstddef>              // offsetof
 #include <cstring>              // strerror
 #include <iostream>
 #include <sstream>
 #include <thread>
 #include <netdb.h>              // gethostbyname()
-#ifndef __APPLE__
+#if !defined(__APPLE__) && !defined(__FreeBSD__)
 #include <linux/un.h>           // sockaddr_un
 #else
 #include <sys/un.h>
 #endif
+#include <sys/socket.h>
 #include <netinet/in.h>         // struct sockaddr_in
 #include <netinet/tcp.h>        // TCP_NODELAY
 #include <signal.h>
@@ -271,7 +273,7 @@ SockClient::openUnixSockMain(const bool errorDisplayST)
     memset((void *)&un, 0x0, sizeof(un));
     un.sun_family = AF_UNIX;
     strncat(un.sun_path, ostr.str().c_str(), sizeof(un.sun_path) - 1);
-    size_t len = sizeof(un.sun_family) + strlen(un.sun_path);
+    size_t len = offsetof(struct sockaddr_un, sun_path) + strlen(un.sun_path);
 
     if (un.sun_path[0] == '@') {
         un.sun_path[0] = 0x0;   // set abstruct namespace mode
