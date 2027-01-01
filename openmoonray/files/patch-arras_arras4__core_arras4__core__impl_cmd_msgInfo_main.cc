--- arras/arras4_core/arras4_core_impl/cmd/msgInfo/main.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/cmd/msgInfo/main.cc
@@ -24,7 +24,7 @@ using namespace arras4::api;
 using namespace arras4::impl;
 using namespace arras4::network;
 
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     #define stat64 stat
 #endif
 
