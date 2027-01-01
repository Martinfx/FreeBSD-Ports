--- moonray/moonray/lib/rendering/mcrt_common/Util.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/mcrt_common/Util.cc
@@ -6,6 +6,10 @@
 
 #include <execinfo.h>  // backtrace
 #include <sys/syscall.h>
+#ifdef __FreeBSD__
+#include <pthread_np.h>
+#include <unistd.h>
+#endif
 #include <tbb/mutex.h>
 
 #include <cstring>
@@ -30,7 +34,11 @@ void
 debugPrintThreadID(const char *contextString)
 {
     if (!contextString) contextString = "-- Thread ID = ";
+#ifdef __FreeBSD__
+    pid_t tid = pthread_getthreadid_np();
+#else
     pid_t tid = syscall(SYS_gettid);
+#endif
 
     // This printing is thread safe.
     std::printf("%s%d\n", contextString, tid);
