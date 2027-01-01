--- moonray/moonray/lib/common/mcrt_util/ProcessStats.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/common/mcrt_util/ProcessStats.cc
@@ -6,6 +6,12 @@
 #include "ProcessStats.h"
 
 #include <unistd.h>
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/resource.h>
+#include <sys/sysctl.h>
+#include <sys/user.h>
+#endif
 #ifdef __APPLE__
 #include <libproc.h>
 #include <mach/mach_time.h>
@@ -37,7 +43,7 @@ ProcessUtilization::getSystemSeconds(const ProcessUtilization &start) const
 
 ProcessStats::ProcessStats()
 {
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__FreeBSD__)
     // Don't need to try to open /proc
 #else
     mStatmFile.open("/proc/self/statm");
@@ -53,7 +59,7 @@ ProcessStats::getBytesRead() const
     std::string inStr;
     int64  bytesRead = 0;
 
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__FreeBSD__)
 
     // TODO: figure a way to gets the process bytes read
 
@@ -96,6 +102,15 @@ ProcessStats::getProcessMemory() const
     }
     mMemoryReadMutex.unlock();
 
+#elif defined(__FreeBSD__)
+
+    struct kinfo_proc info;
+    size_t len = sizeof(info);
+    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid() };
+    if (sysctl(mib, 4, &info, &len, nullptr, 0) == 0) {
+        currentMemoryUsage = static_cast<int64>(info.ki_rssize) * sysconf(_SC_PAGE_SIZE);
+    }
+
 #else
 
     mMemoryReadMutex.lock();
@@ -151,6 +166,14 @@ ProcessStats::getProcessUtilization() const
     }
     mSystemUtilMutex.unlock();
 
+#elif defined(__FreeBSD__)
+
+    struct rusage usage = {};
+    getrusage(RUSAGE_SELF, &usage);
+    const int64 ticks = sysconf(_SC_CLK_TCK);
+    result.userTime = usage.ru_utime.tv_sec * ticks + usage.ru_utime.tv_usec * ticks / 1000000;
+    result.systemTime = usage.ru_stime.tv_sec * ticks + usage.ru_stime.tv_usec * ticks / 1000000;
+
 #else
 
     mSystemUtilMutex.lock();
