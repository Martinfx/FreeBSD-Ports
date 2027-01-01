--- moonray/moonray_arras/mcrt_dataio/lib/share/sock/SockServerConnection.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray_arras/mcrt_dataio/lib/share/sock/SockServerConnection.cc
@@ -9,6 +9,7 @@
 #include <scene_rdl2/common/grid_util/SockUtil.h>
 
 #include <iostream>
+#include <sys/socket.h>
 #include <netinet/in.h>
 #include <netinet/tcp.h>        // TCP_NODELAY
 
