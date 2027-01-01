--- moonray/scene_rdl2/tests/lib/render/util/TestThreadPoolExecutor.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/tests/lib/render/util/TestThreadPoolExecutor.cc
@@ -14,6 +14,9 @@
 #ifndef PLATFORM_APPLE
 #include <pthread.h> // pthread_getaffinity_np
 #include <sched.h> // sched_getaffinity
+#ifdef __FreeBSD__
+#include <pthread_np.h>
+#endif
 #endif // end of Not PLATFORM_APPLE
 
 // This directive should not commented out for the release version.
