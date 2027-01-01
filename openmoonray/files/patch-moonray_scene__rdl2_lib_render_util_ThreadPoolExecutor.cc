--- moonray/scene_rdl2/lib/render/util/ThreadPoolExecutor.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/render/util/ThreadPoolExecutor.cc
@@ -8,6 +8,9 @@
 #include <atomic>
 #include <iostream>
 #include <pthread.h> // pthread_setaffinity_np
+#ifdef __FreeBSD__
+#include <pthread_np.h>
+#endif
 #include <sstream>
 #include <thread>
 #include <chrono>
