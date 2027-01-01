--- moonray/moonray/lib/rendering/rndr/RenderContext.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rndr/RenderContext.cc
@@ -67,8 +67,12 @@
 #include <cstddef>
 #include <cstdint>
 #ifndef __APPLE__
+#ifdef __FreeBSD__
+#define malloc_trim(pad) ((void)0) // jemalloc returns unused memory by itself
+#else
 #include <malloc.h>
 #endif
+#endif
 #include <memory>
 #include <thread>
 #include <string>
