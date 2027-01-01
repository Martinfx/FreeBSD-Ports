--- moonray/moonray/lib/rendering/rndr/ImageWriteDriver.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rndr/ImageWriteDriver.cc
@@ -17,9 +17,16 @@
 #include <cstdlib>              // getenv, EXIT_SUCCESS
 #include <iomanip>              // std::put_time
 #ifndef __APPLE__
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#include <sys/user.h>           // kinfo_proc
+#define malloc_trim(pad) ((void)0) // jemalloc returns unused memory by itself
+#else
 #include <malloc.h>             // malloc_trim
 #include <sys/sysinfo.h>        // sysinfo
 #endif
+#endif
 #include <sys/types.h>          // getpid
 #include <unistd.h>             // getpid, gethostname
 
@@ -286,6 +293,13 @@ size_t
 ImageWriteDriver::getProcMemUsage()
 // Return current process memory size (rss size and not include vsize) for debug
 {
+#ifdef __FreeBSD__
+    struct kinfo_proc info;
+    size_t len = sizeof(info);
+    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid() };
+    if (sysctl(mib, 4, &info, &len, nullptr, 0) != 0) return 0;
+    return static_cast<size_t>(info.ki_rssize) * sysconf(_SC_PAGE_SIZE);
+#else
     std::ifstream stat_stream("/proc/self/stat", std::ios_base::in);
 
     std::string pid, comm, state, ppid, pgrp, session, tty_nr;
@@ -306,6 +320,7 @@ ImageWriteDriver::getProcMemUsage()
 
     // return vsize + rssByteSize;
     return rssByteSize;         // Only return rss size
+#endif
 }
 
 std::string
