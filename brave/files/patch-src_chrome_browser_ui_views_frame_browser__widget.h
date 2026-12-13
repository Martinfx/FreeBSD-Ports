--- src/chrome/browser/ui/views/frame/browser_widget.h.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/views/frame/browser_widget.h
@@ -66,7 +66,7 @@ class BrowserWidget : public views::Widg
 
   ~BrowserWidget() override;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   // Returns whether the frame is in a tiled state.
   bool tiled() const { return tiled_; }
   void set_tiled(bool tiled) { tiled_ = tiled; }
@@ -205,7 +205,7 @@ class BrowserWidget : public views::Widg
   base::RepeatingCallbackList<void(bool is_dragging)>
       tab_dragging_status_changed_callbacks_;
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   bool tiled_ = false;
 #endif
 };
