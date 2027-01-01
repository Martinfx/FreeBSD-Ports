--- arras/arras4_core/arras4_network/lib/network/SocketPeer.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_network/lib/network/SocketPeer.cc
@@ -69,7 +69,7 @@ typedef SSIZE_T ssize_t;
         } while (0)
 #endif
 
-#ifdef PLATFORM_LINUX
+#if defined(PLATFORM_LINUX) && !defined(__FreeBSD__)
 #include <linux/un.h>
 #endif
 
@@ -199,9 +199,9 @@ namespace arras4 {
 #ifdef PLATFORM_WINDOWS
             // no strerror_r() on Windows, but strerror() is threadsafe
             return std::string(strerror(aErrno));
-#elif defined PLATFORM_LINUX
+#elif defined(PLATFORM_LINUX) && !defined(__FreeBSD__)
             return std::string(strerror_r(aErrno, buffer, sizeof(buffer)));
-#elif defined PLATFORM_APPLE
+#elif defined(PLATFORM_APPLE) || defined(__FreeBSD__)
             int err = strerror_r(aErrno, buffer, sizeof(buffer));
             return std::string(buffer);
 #endif
