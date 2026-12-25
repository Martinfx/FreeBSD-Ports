--- src/chrome/browser/ui/views/picture_in_picture/document_pip_host.cc.orig	2026-12-16 21:20:48 UTC
+++ src/chrome/browser/ui/views/picture_in_picture/document_pip_host.cc
@@ -74,7 +74,7 @@
 #include "chrome/browser/ui/views/picture_in_picture/document_pip_native_widget_mac.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "chrome/browser/ui/views/picture_in_picture/document_pip_native_widget_aura_linux.h"
 #endif
 
@@ -337,7 +337,7 @@ void DocumentPipHost::CreateAndShowPipW
   // primary display's origin.
   params.bounds = initial_bounds;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   widget_ = CreateDocumentPipWidgetLinux(this, params);
 #else
   widget_ = std::make_unique<views::Widget>();
