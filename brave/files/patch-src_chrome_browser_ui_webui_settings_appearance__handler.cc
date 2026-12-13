--- src/chrome/browser/ui/webui/settings/appearance_handler.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/webui/settings/appearance_handler.cc
@@ -39,7 +39,7 @@ void AppearanceHandler::RegisterMessages
       "useDefaultTheme",
       base::BindRepeating(&AppearanceHandler::HandleUseTheme,
                           base::Unretained(this), ui::SystemTheme::kDefault));
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   web_ui()->RegisterMessageCallback(
       "useGtkTheme",
       base::BindRepeating(&AppearanceHandler::HandleUseTheme,
