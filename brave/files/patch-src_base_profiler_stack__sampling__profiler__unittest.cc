--- src/base/profiler/stack_sampling_profiler_unittest.cc.orig	2026-12-13 22:48:31 UTC
+++ src/base/profiler/stack_sampling_profiler_unittest.cc
@@ -46,7 +46,7 @@
 
 #include <intrin.h>
 #include <malloc.h>
-#else
+#elif !BUILDFLAG(IS_BSD)
 #include <alloca.h>
 #endif
 
