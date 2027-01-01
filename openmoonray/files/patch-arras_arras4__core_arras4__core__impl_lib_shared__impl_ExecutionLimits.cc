--- arras/arras4_core/arras4_core_impl/lib/shared_impl/ExecutionLimits.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/lib/shared_impl/ExecutionLimits.cc
@@ -82,6 +82,10 @@ namespace arras4 {
 /* static */ bool
 ExecutionLimits::setAffinityForProcess(const cpu_set_t& cpuSet, pid_t pid)
 {
+#ifdef __FreeBSD__
+    // this applies to all the threads of the process
+    return sched_setaffinity(pid, sizeof(cpuSet), &cpuSet) == 0;
+#else
     // Open the directory with the list of threads for this process
     // This should only fail if the process has gone away
     std::string dirname = "/proc/";
@@ -104,6 +108,7 @@ ExecutionLimits::setAffinityForProcess(const cpu_set_t& cpuSet, pid_t pid)
     }
     closedir(dir);
     return true;
+#endif // __FreeBSD__
 }
 #endif // PLATFORM_LINUX
 
