--- moonray/moonray/lib/rendering/rndr/RenderStatistics.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rndr/RenderStatistics.cc
@@ -42,6 +42,11 @@
 # endif
 #endif
 
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#endif
+
 namespace moonray {
 namespace rndr {
 
@@ -123,7 +128,13 @@ getExecutablePath()
 {
     // readlink does not append '\0'
     char dest[PATH_MAX] = {0};
+#ifdef __FreeBSD__
+    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1 };
+    size_t len = sizeof(dest);
+    if (sysctl(mib, 4, dest, &len, nullptr, 0) != 0) {
+#else
     if (readlink("/proc/self/exe", dest, PATH_MAX - 1) < 0) {
+#endif
         throw std::runtime_error(std::string("Unable to get self path: ") + getErrorDescription());
     }
     return dest;
