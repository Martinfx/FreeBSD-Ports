--- moonray/scene_rdl2/lib/common/platform/Platform.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/platform/Platform.cc
@@ -73,6 +73,10 @@ namespace util {
 #include <errno.h>
 #include <string.h>
 
+#ifndef MAP_NORESERVE
+#define MAP_NORESERVE 0
+#endif
+
 namespace scene_rdl2 {
 namespace util {
 // Intel: namespace embree {
