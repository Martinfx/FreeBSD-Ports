--- src/chrome/browser/ui/views/frame/system_menu_model_delegate.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/views/frame/system_menu_model_delegate.cc
@@ -32,7 +32,7 @@
 #include "chromeos/ui/frame/desks/move_to_desks_menu_model.h"
 #endif
 
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 #include "chrome/common/pref_names.h"
 #endif
 
@@ -54,7 +54,7 @@ bool SystemMenuModelDelegate::IsCommandI
   if (auto result = MaybeHandleBraveCommand(command_id, browser_); result.has_value()) {
     return *result;
   }
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (command_id == IDC_USE_SYSTEM_TITLE_BAR) {
     PrefService* prefs = browser_->GetProfile()->GetPrefs();
     return !prefs->GetBoolean(prefs::kUseCustomChromeFrame);
@@ -98,7 +98,7 @@ bool SystemMenuModelDelegate::IsCommandI
 }
 
 bool SystemMenuModelDelegate::IsCommandIdVisible(int command_id) const {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   bool is_maximized = browser_->GetWindow()->IsMaximized();
   switch (command_id) {
     case IDC_MAXIMIZE_WINDOW:
