--- moonray/scene_rdl2/lib/common/platform/Platform.h.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/platform/Platform.h
@@ -212,6 +212,12 @@
 //#define __restrict           __restrict
 //#define __thread             __thread
 #define __align(...)           __attribute__((aligned(__VA_ARGS__)))
+#ifdef __FreeBSD__
+// this has other definitions of these, which must not come later
+#include <sys/param.h>
+#undef ALIGN
+#undef CACHE_LINE_SIZE
+#endif
 #define ALIGN(x)               __attribute__((aligned(x)))
 #define CACHE_LINE_SIZE        64u
 #define CACHE_ALIGN            __align(CACHE_LINE_SIZE)
