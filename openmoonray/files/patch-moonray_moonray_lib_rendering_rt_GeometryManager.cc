--- moonray/moonray/lib/rendering/rt/GeometryManager.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rt/GeometryManager.cc
@@ -42,8 +42,12 @@
 #include <tbb/parallel_for_each.h>
 
 #ifndef __APPLE__
+#ifdef __FreeBSD__
+#define malloc_trim(pad) ((void)0) // jemalloc returns unused memory by itself
+#else
 #include <malloc.h>    // malloc_trim
 #endif
+#endif
 
 namespace moonray {
 namespace rt {
