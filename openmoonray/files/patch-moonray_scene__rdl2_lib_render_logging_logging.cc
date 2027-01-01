--- moonray/scene_rdl2/lib/render/logging/logging.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/render/logging/logging.cc
@@ -24,6 +24,12 @@
 #include <string>
 #include <cstdio>
 
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#include <unistd.h>
+#endif
+
 #ifdef __APPLE__
 #include <libproc.h>
 #endif
@@ -60,6 +66,20 @@ getProcessArgs()
     }
 #endif
 
+#ifdef __FreeBSD__
+    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_ARGS, getpid() };
+    size_t len = 0;
+    if (sysctl(mib, 4, nullptr, &len, nullptr, 0) == 0 && len > 0) {
+        std::string buffer(len, '\0');
+        if (sysctl(mib, 4, &buffer[0], &len, nullptr, 0) == 0) {
+            for (size_t i = 0; i < len; ) {
+                args.push_back(buffer.c_str() + i);
+                i += args.back().size() + 1;
+            }
+        }
+    }
+#endif
+
 #ifdef __APPLE__
     pid_t pid = getpid();
     char pathbuf[PROC_PIDPATHINFO_MAXSIZE];
