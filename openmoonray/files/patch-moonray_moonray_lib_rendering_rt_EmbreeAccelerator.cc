--- moonray/moonray/lib/rendering/rt/EmbreeAccelerator.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rt/EmbreeAccelerator.cc
@@ -31,6 +31,9 @@
 
 #include <tbb/concurrent_unordered_map.h>
 
+#include <cstddef>
+#include <cstring>
+
 namespace scene_rdl2 {
 using namespace math;
 using namespace util;
@@ -801,7 +804,19 @@ EmbreeAccelerator::intersect(mcrt_common::Ray& ray) const
     rtcInitIntersectArguments(&args);
     args.context = &context.mRtcContext;
 
+#ifdef RTC_GEOMETRY_INSTANCE_ARRAY
+    // Since Embree 4.3, RTCHit has an instPrimID member after instID, where Ray
+    // has ext.materialID, so Embree must not write its hits into the Ray.
+    constexpr size_t rayHitSize = offsetof(RTCRayHit, hit.instPrimID);
+    static_assert(rayHitSize == 80, "RTCRayHit doesn't match the members of Ray before ext");
+    RTCRayHit rayHit;
+    std::memcpy(static_cast<void*>(&rayHit), static_cast<const void*>(&ray), rayHitSize);
+    rayHit.hit.instPrimID[0] = RTC_INVALID_GEOMETRY_ID;
+    rtcIntersect1(mRootScene, &rayHit, &args);
+    std::memcpy(static_cast<void*>(&ray), static_cast<const void*>(&rayHit), rayHitSize);
+#else
     rtcIntersect1(mRootScene, (RTCRayHit*)&ray, &args);
+#endif
 
     if (ray.geomID != RTC_INVALID_GEOMETRY_ID &&
         ray.instID == RTC_INVALID_GEOMETRY_ID) {
