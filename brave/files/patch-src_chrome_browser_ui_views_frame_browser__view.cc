--- src/chrome/browser/ui/views/frame/browser_view.cc.orig	2026-12-16 21:20:48 UTC
+++ src/chrome/browser/ui/views/frame/browser_view.cc
@@ -1775,7 +1775,7 @@ void BrowserView::Activate() {
     }
   }
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Ozone platform windows ignore activation requests while unmapped, so
   // activating a window that was never shown would leave the previously active
   // window active. Show the window instead, which also activates it. This
@@ -2562,7 +2562,7 @@ void BrowserView::ToolbarSizeChanged(bo
 }
 
 void BrowserView::TabDraggingStatusChanged(bool is_dragging) {
-#if !BUILDFLAG(IS_LINUX)
+#if !BUILDFLAG(IS_LINUX) && !BUILDFLAG(IS_BSD)
   UpdateFastResizeForContentViews(is_dragging);
 
   if (!is_dragging) {
