--- moonray/scene_rdl2/lib/common/rec_time/RecTime.h.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/rec_time/RecTime.h
@@ -67,7 +67,11 @@ public:
     static uint64_t getCurrentNanoSec()
     {
         timespec ts;
+#ifdef CLOCK_MONOTONIC_RAW
         clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
+#else
+        clock_gettime(CLOCK_MONOTONIC, &ts);
+#endif
         return static_cast<uint64_t>(ts.tv_sec) * 1000000000ull + static_cast<uint64_t>(ts.tv_nsec); // return ns
     }
 
