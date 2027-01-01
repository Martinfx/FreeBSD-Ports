--- arras/arras4_core/arras4_network/lib/network/IPCSocketPeer.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_network/lib/network/IPCSocketPeer.cc
@@ -30,13 +30,14 @@ typedef SSIZE_T ssize_t;
 
 #include <assert.h>
 #include <errno.h>
+#include <stddef.h>
 #include <stdlib.h>
 #include <string.h>
 #include <sstream>
 
-#ifdef PLATFORM_LINUX
+#if defined(PLATFORM_LINUX) && !defined(__FreeBSD__)
     #include <linux/un.h>
-#elif defined PLATFORM_APPLE
+#elif defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     #include <sys/un.h>
 #endif
 
@@ -113,7 +114,7 @@ IPCSocketPeer::listen(const std::string& aIPCName, int aMaxPendingConnections)
     addr.sun_family = AF_UNIX;
     // the name size was checked to fit in UNIX_PATH_MAX above
     strcpy(addr.sun_path, aIPCName.c_str());
-    size_t len = sizeof(addr.sun_family) + strlen(addr.sun_path);
+    size_t len = offsetof(struct sockaddr_un, sun_path) + strlen(addr.sun_path);
 
     if (::bind(mSocket, reinterpret_cast<struct sockaddr*>(&addr), (socklen_t)len) < 0) {
         // save errno before doing anything else
@@ -183,7 +184,7 @@ IPCSocketPeer::connect(const std::string& aIPCName)
     addr.sun_family = AF_UNIX;
     // the name size was checked to fit in UNIX_PATH_MAX above
     strcpy(addr.sun_path, aIPCName.c_str());
-    size_t len = sizeof(addr.sun_family) + strlen(addr.sun_path);
+    size_t len = offsetof(struct sockaddr_un, sun_path) + strlen(addr.sun_path);
 
     if (::connect(mSocket, (const sockaddr*)&addr, (socklen_t)len) < 0) {
         // save errno before doing anything else
