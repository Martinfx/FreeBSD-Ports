--- arras/arras4_core/arras4_core_impl/lib/computation_impl/PerformanceMonitor.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/lib/computation_impl/PerformanceMonitor.cc
@@ -14,8 +14,40 @@
 #include <string>
 #include <fstream>
 
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/resource.h>
+#include <sys/sysctl.h>
+#include <sys/user.h>
+#endif
+
 namespace {
-       
+
+#ifdef __FreeBSD__
+bool getProcInfo(struct kinfo_proc& info)
+{
+    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid() };
+    size_t len = sizeof(info);
+    return sysctl(mib, 4, &info, &len, nullptr, 0) == 0;
+}
+
+void getCpuUsage(unsigned long& ticks, long& num_threads)
+{
+    struct rusage usage = {};
+    getrusage(RUSAGE_SELF, &usage);
+    const double seconds = usage.ru_utime.tv_sec + usage.ru_stime.tv_sec +
+        (usage.ru_utime.tv_usec + usage.ru_stime.tv_usec) * 1e-6;
+    ticks = static_cast<unsigned long>(seconds * sysconf(_SC_CLK_TCK));
+    struct kinfo_proc info;
+    num_threads = getProcInfo(info) ? info.ki_numthreads : 0;
+}
+
+size_t getMemUsage()
+{
+    struct kinfo_proc info;
+    return getProcInfo(info) ? static_cast<size_t>(info.ki_size) : 0;
+}
+#else
 void getCpuUsage(unsigned long& ticks, long& num_threads)
 {
    std::ifstream input("/proc/self/stat");
@@ -68,6 +100,7 @@ size_t getMemUsage()
     }
     return memoryUsagePages * 4096; 
 }
+#endif
 
 } // namespace {
 
