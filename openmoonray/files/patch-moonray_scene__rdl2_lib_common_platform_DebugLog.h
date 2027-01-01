--- moonray/scene_rdl2/lib/common/platform/DebugLog.h.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/platform/DebugLog.h
@@ -62,12 +62,18 @@
   #include <sys/time.h>
   #include <unistd.h>
   #include <sys/syscall.h>
-#if !defined(__APPLE__)
+#if defined(__FreeBSD__)
+  #include <pthread_np.h>
+#elif !defined(__APPLE__)
   #include <bits/syscall.h>
 #else
   #define __NR_gettid SYS_thread_selfid
 #endif // __APPLE__
+#if defined(__FreeBSD__)
+  #define TSLOG_TID pthread_getthreadid_np()
+#else
   #define TSLOG_TID syscall(__NR_gettid)
+#endif
   #define TSLOG_PID getpid()
   #define TSLOG_SYSTEM_PATH_SEPARATOR "/"
 #endif
