--- moonray/moonray_arras/mcrt_computation/lib/common/rec_load/RecLoad.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray_arras/mcrt_computation/lib/common/rec_load/RecLoad.cc
@@ -16,6 +16,12 @@
 #include <time.h>
 #include <unistd.h>
 
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/resource.h> // CPUSTATES
+#include <sys/sysctl.h>
+#endif
+
 namespace mcrt_computation {
 namespace rec_load {
 
@@ -430,6 +436,21 @@ RecLoad::getCoresSpec()
 {
     mCoresSpec.clear();
 
+#ifdef __FreeBSD__
+    int ncpu = 0;
+    size_t len = sizeof(ncpu);
+    if (sysctlbyname("hw.ncpu", &ncpu, &len, nullptr, 0) != 0) return false;
+    char model[256] = {0};
+    len = sizeof(model) - 1;
+    sysctlbyname("hw.model", model, &len, nullptr, 0);
+    int mHz = 0;
+    len = sizeof(mHz);
+    sysctlbyname("hw.clockrate", &mHz, &len, nullptr, 0);
+    for (int i = 0; i < ncpu; ++i) {
+        mCoresSpec.emplace_back(RecLoadCoreSpec(model, static_cast<float>(mHz), 0, 0.0f));
+    }
+    return true;
+#else
     std::ifstream ifs("/proc/cpuinfo");
     if (ifs.fail()) return false;
 
@@ -473,6 +494,7 @@ RecLoad::getCoresSpec()
     }
 
     return true;
+#endif
 }
 
 void
@@ -548,6 +570,19 @@ RecLoad::getCoresStat(std::vector<RecLoadCoreStat> &coresStat)
 // get cores current status from /proc/stat
 //
 {
+#ifdef __FreeBSD__
+    std::vector<long> times(coresStat.size() * CPUSTATES);
+    size_t len = times.size() * sizeof(long);
+    if (sysctlbyname("kern.cp_times", times.data(), &len, nullptr, 0) != 0) return false; // error
+    for (size_t coreId = 0; coreId < coresStat.size(); ++coreId) {
+        const long* t = &times[coreId * CPUSTATES];
+        coresStat[coreId].set(static_cast<float>(t[CP_USER]),
+                              static_cast<float>(t[CP_NICE]),
+                              static_cast<float>(t[CP_SYS] + t[CP_INTR]),
+                              static_cast<float>(t[CP_IDLE]));
+    }
+    return true;
+#else
     std::ifstream ifs("/proc/stat");
     if (ifs.fail()) return false; // error
 
@@ -571,6 +606,7 @@ RecLoad::getCoresStat(std::vector<RecLoadCoreStat> &coresStat)
         }
     }
     return true;
+#endif
 }
 
 std::string
