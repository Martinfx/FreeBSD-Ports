--- moonray/scene_rdl2/lib/common/grid_util/ShmFb.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/grid_util/ShmFb.cc
@@ -17,6 +17,10 @@
 #include <x86intrin.h>          // _mm_cvtps_ph, _cvtph_ps : for GCC build
 #endif // end !__INTEL_COMPILER
 #include <fstream>
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#endif
 #endif 
 
 namespace scene_rdl2 {
@@ -302,6 +306,13 @@ ShmFb::getShmMaxByte()
         return 0;               // error
     }
     return static_cast<size_t>(shmMaxByte);
+#elif defined(__FreeBSD__)
+    unsigned long shmMaxByte = 0;
+    size_t len = sizeof(shmMaxByte);
+    if (sysctlbyname("kern.ipc.shmmax", &shmMaxByte, &len, nullptr, 0) == -1) {
+        return 0;               // error
+    }
+    return shmMaxByte;
 #else // else __APPLE__
     const std::string shmMaxPath = "/proc/sys/kernel/shmmax";
     std::ifstream shmMaxFile(shmMaxPath);
@@ -432,6 +443,7 @@ ShmFbManager::ShmFbManager(const int shmId, const bool readOnlyAccess)
     //------------------------------
 
     const size_t shmSize = ShmFb::retrieveShmDataSize(mShmAddr);
+    setExactShmSize(shmSize);
     if (mShmSize != shmSize) {
         std::ostringstream ostr;
         ostr << "ShmFbManager::ShmFbManager(shmId:" << shmId << ") shared memory size mismatch"
@@ -546,6 +558,7 @@ ShmFbCtrlManager::ShmFbCtrlManager(const int shmId, const bool readOnlyAccess)
     //------------------------------
 
     const size_t shmSize = ShmFbCtrl::retrieveShmDataSize(mShmAddr);
+    setExactShmSize(shmSize);
     if (mShmSize != shmSize) {
         std::ostringstream ostr;
         ostr << "ShmFbCtrlManager::ShmFbCtrlManager(shmId:" << shmId << ") shared memory size mismatch"
