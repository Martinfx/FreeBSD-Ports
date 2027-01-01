--- moonray/moonray/lib/rendering/pbr/core/Aov.hh.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/pbr/core/Aov.hh
@@ -7,7 +7,7 @@
 #include <scene_rdl2/common/platform/HybridUniformData.hh>
 
 // Sizeof members of STL types for ispc
-#if defined(__APPLE__)
+#if defined(__APPLE__) || defined(__FreeBSD__) // libc++
 #define SIZEOF_BGEXTRAAOVS          24
 #define SIZEOF_LPE_STATEMACHINE     8
 #define SIZEOF_LABELSUBSTITUTIONS   40
