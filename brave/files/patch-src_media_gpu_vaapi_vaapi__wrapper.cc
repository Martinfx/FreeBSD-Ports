--- src/media/gpu/vaapi/vaapi_wrapper.cc.orig	2026-12-13 22:48:31 UTC
+++ src/media/gpu/vaapi/vaapi_wrapper.cc
@@ -85,7 +85,7 @@
 using media_gpu_vaapi::kModuleVa_prot;
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "base/strings/string_split.h"
 #endif
 
