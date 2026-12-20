--- src/brave/chromium_src/chrome/browser/ui/views/frame/browser_frame_view_factory_views.cc.orig	2026-12-13 22:48:31 UTC
+++ src/brave/chromium_src/chrome/browser/ui/views/frame/browser_frame_view_factory_views.cc
@@ -12,13 +12,13 @@
 #include "brave/browser/ui/views/frame/brave_browser_frame_view_win.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD))
 #include "brave/browser/ui/views/frame/brave_browser_frame_view_linux_native.h"
 #endif
 
 #include <chrome/browser/ui/views/frame/browser_frame_view_factory_views.cc>
 
-#if BUILDFLAG(IS_LINUX)
+#if (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD))
 static_assert(
     std::is_same_v<std::unique_ptr<BraveOpaqueBrowserFrameView>,
                    std::invoke_result_t<
@@ -27,4 +27,4 @@ static_assert(
                        BrowserView*>>,
     "CreateOpaqueBrowserFrameViewLinux is not returning "
     "BraveOpaqueBrowserFrameView");
-#endif  // BUILDFLAG(IS_LINUX)
+#endif  // (BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD))
