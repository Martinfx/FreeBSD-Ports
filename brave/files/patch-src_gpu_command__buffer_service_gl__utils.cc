--- src/gpu/command_buffer/service/gl_utils.cc.orig	2026-12-16 21:20:48 UTC
+++ src/gpu/command_buffer/service/gl_utils.cc
@@ -31,7 +31,7 @@
 #include "ui/ozone/public/surface_factory_ozone.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "third_party/libdrm/src/include/drm/drm_fourcc.h"
 #include "ui/gl/gl_display.h"
 #include "ui/gl/gl_surface_egl.h"
@@ -389,7 +389,7 @@ void PopulateDRMCapabilities(Capabiliti
 }
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 bool LinearDmaBufRequiresExternalSampler(uint32_t drm_format) {
   gl::GLDisplayEGL* display = gl::GLSurfaceEGL::GetGLDisplayEGL();
   if (!display || !display->IsInitialized() ||
