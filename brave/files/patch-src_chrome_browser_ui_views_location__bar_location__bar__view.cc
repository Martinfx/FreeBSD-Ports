--- src/chrome/browser/ui/views/location_bar/location_bar_view.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/views/location_bar/location_bar_view.cc
@@ -2111,7 +2111,7 @@ void LocationBarView::OnPopupStateChange
     }
   }
 
-#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (new_state != OmniboxPopupState::kNone) {
     // Close any overlapping user education bubbles when any popup opens.
     // It's not great for promos to overlap the omnibox if the user opens the
