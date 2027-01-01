--- moonray/scene_rdl2/lib/common/grid_util/CpuSocketUtil.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/grid_util/CpuSocketUtil.cc
@@ -18,6 +18,12 @@
 #include <iostream> // debug
 #endif // end DEBUG_MSG
 
+#ifdef __FreeBSD__
+#include <sys/param.h>
+#include <sys/cpuset.h>
+#include <sys/sysctl.h>
+#endif
+
 namespace scene_rdl2 {
 namespace grid_util {
 
@@ -375,6 +381,32 @@ CpuSocketUtil::setupLocalhostCpuInfo(std::vector<int>& cpuIdWorkTbl,
                                      std::vector<int>& socketIdWorkTbl,
                                      std::string& errMsg)
 {
+#ifdef __FreeBSD__
+    // There is no simple way to get the sockets, use the NUMA domains.
+    int cpuTotal = 0;
+    size_t len = sizeof(cpuTotal);
+    if (sysctlbyname("hw.ncpu", &cpuTotal, &len, nullptr, 0) != 0) {
+        errMsg = "Could not get sysctl hw.ncpu";
+        return false;
+    }
+    int domainTotal = 1;
+    len = sizeof(domainTotal);
+    sysctlbyname("vm.ndomains", &domainTotal, &len, nullptr, 0);
+    for (int cpuId = 0; cpuId < cpuTotal; ++cpuId) {
+        int socketId = 0;
+        for (int domain = 1; domain < domainTotal; ++domain) {
+            cpuset_t mask;
+            if (cpuset_getaffinity(CPU_LEVEL_WHICH, CPU_WHICH_DOMAIN, domain, sizeof(mask), &mask) == 0 &&
+                CPU_ISSET(cpuId, &mask)) {
+                socketId = domain;
+                break;
+            }
+        }
+        cpuIdWorkTbl.push_back(cpuId);
+        socketIdWorkTbl.push_back(socketId);
+    }
+    return true;
+#else // !__FreeBSD__
     std::ifstream ifs("/proc/cpuinfo");
     if (!ifs) {
         errMsg = "Could not open /proc/cpuinfo";
@@ -416,6 +448,7 @@ CpuSocketUtil::setupLocalhostCpuInfo(std::vector<int>& cpuIdWorkTbl,
     ifs.close();
 
     return true;
+#endif // end of !__FreeBSD__
 }
 
 void
