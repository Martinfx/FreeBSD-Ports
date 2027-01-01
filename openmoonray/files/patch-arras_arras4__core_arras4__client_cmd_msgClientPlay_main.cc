--- arras/arras4_core/arras4_client/cmd/msgClientPlay/main.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_client/cmd/msgClientPlay/main.cc
@@ -36,7 +36,7 @@
 
 namespace bpo = boost::program_options;
 
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
 #define stat64 stat
 #endif
 
