--- arras/distributed/arras4_node/cmd/node/ArrasNode.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/distributed/arras4_node/cmd/node/ArrasNode.cc
@@ -30,7 +30,7 @@
 #include <ifaddrs.h>
 #include <netdb.h>
 #include <net/if.h>
-#ifndef __APPLE__
+#if !defined(__APPLE__) && !defined(__FreeBSD__)
 #include <malloc.h>
 #endif
 
@@ -42,7 +42,7 @@
 # endif
 #endif
 
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__FreeBSD__)
 extern char** environ;
 #endif
 
@@ -613,7 +613,7 @@ ArrasNode::calcResources()
 
     arras4::impl::getPlatformInfo(mPlatformInfo);
 
-#ifndef __APPLE__
+#if !defined(__APPLE__) && !defined(__FreeBSD__)
     // don't allocate so much memory for malloc arenas
     mallopt(M_ARENA_MAX, 2);
 #endif
