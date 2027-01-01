--- arras/arras4_core/arras4_network/lib/httpserver/HttpServer.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_network/lib/httpserver/HttpServer.cc
@@ -322,8 +322,8 @@ HttpServer::HttpServer(unsigned short aListenPort,
         }
     }
 
-#ifdef PLATFORM_APPLE
-    // Apple-TODO: Figure this one out.
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
+    // no epoll
     unsigned int flags = (MHD_USE_SELECT_INTERNALLY ); 
 #else
     unsigned int flags = (MHD_USE_SELECT_INTERNALLY |
