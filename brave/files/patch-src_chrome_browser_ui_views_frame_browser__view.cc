--- src/chrome/browser/ui/views/frame/browser_view.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/views/frame/browser_view.cc
@@ -2556,7 +2556,7 @@ void BrowserView::ToolbarSizeChanged(boo
 }
 
 void BrowserView::TabDraggingStatusChanged(bool is_dragging) {
-#if !BUILDFLAG(IS_LINUX)
+#if !BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   UpdateFastResizeForContentViews(is_dragging);
 
   if (!is_dragging) {
