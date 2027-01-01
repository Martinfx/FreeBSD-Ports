--- arras/arras4_core/arras4_network/lib/network/InetSocketPeer.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_network/lib/network/InetSocketPeer.cc
@@ -33,7 +33,7 @@ typedef SSIZE_T ssize_t;
 #include <string.h>
 #include <sstream>
 
-#ifdef PLATFORM_LINUX
+#if defined(PLATFORM_LINUX) && !defined(__FreeBSD__)
 #include <linux/un.h>
 #endif
 
