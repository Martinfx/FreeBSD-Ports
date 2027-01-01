--- moonray/moonray/lib/rendering/rndr/RenderFramePasses.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rndr/RenderFramePasses.cc
@@ -58,6 +58,10 @@
 
 #include <atomic>
 #include <iostream>
+#include <pthread.h>
+#ifdef __FreeBSD__
+#include <pthread_np.h>
+#endif
 #include <memory>
 #include <sched.h>
 #include <sstream>
@@ -134,7 +138,7 @@ recordMcrtThreadPlacement(McrtThreadPlacement& rec,
 
     cpu_set_t set;
     CPU_ZERO(&set);
-    if (::sched_getaffinity(0, sizeof(set), &set) == 0) { // get current affinity mask of this thread
+    if (pthread_getaffinity_np(pthread_self(), sizeof(set), &set) == 0) { // get current affinity mask of this thread
         rec.mAffinityCpuCount = static_cast<size_t>(CPU_COUNT(&set));
         rec.mAffinityHasExpectedCpu =
             (expectedCpu >= 0 && expectedCpu < CPU_SETSIZE && CPU_ISSET(expectedCpu, &set));
