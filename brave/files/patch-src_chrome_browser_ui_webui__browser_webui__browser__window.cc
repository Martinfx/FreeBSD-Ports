--- src/chrome/browser/ui/webui_browser/webui_browser_window.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/webui_browser/webui_browser_window.cc
@@ -77,7 +77,7 @@ const char* const kWebUIBrowserWindowKey
 
 // Copied from chrome/browser/ui/views/frame/browser_widget.cc.
 bool IsUsingLinuxSystemTheme(Profile* profile) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   return ThemeServiceFactory::GetForProfile(profile)->UsingSystemTheme();
 #else
   return false;
