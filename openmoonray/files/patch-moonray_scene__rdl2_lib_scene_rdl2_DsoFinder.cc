--- moonray/scene_rdl2/lib/scene/rdl2/DsoFinder.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/scene/rdl2/DsoFinder.cc
@@ -12,6 +12,12 @@
 
 #include <filesystem>
 
+#ifdef __FreeBSD__
+#include <climits>
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#endif
+
 namespace scene_rdl2 {
 namespace rdl2 {
 
@@ -82,6 +88,12 @@ DsoFinder::guessDsoPath()
         char exePathCStr[MAX_PATH];
         ::GetModuleFileNameA(nullptr, exePathCStr, MAX_PATH);
         std::filesystem::path exePath(exePathCStr);
+#elif defined(__FreeBSD__)
+        char exePathCStr[PATH_MAX] = {0};
+        size_t exePathLen = sizeof(exePathCStr);
+        int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1 };
+        if (sysctl(mib, 4, exePathCStr, &exePathLen, nullptr, 0) != 0) return dsoPath;
+        std::filesystem::path exePath(exePathCStr);
 #else
         std::filesystem::path exePath("/proc/self/exe");
         exePath = std::filesystem::canonical(exePath);
