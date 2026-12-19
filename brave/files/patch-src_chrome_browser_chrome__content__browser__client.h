--- src/chrome/browser/chrome_content_browser_client.h.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/chrome_content_browser_client.h
@@ -593,7 +593,7 @@ class ChromeContentBrowserClient : publi
       const GURL& site_url) override;
   std::unique_ptr<content::TracingDelegate> CreateTracingDelegate() override;
   bool IsSystemWideTracingEnabled() override;
-#if BUILDFLAG(IS_POSIX) && !BUILDFLAG(IS_MAC)
+#if BUILDFLAG(IS_POSIX) && !BUILDFLAG(IS_MAC) && !BUILDFLAG(IS_BSD)
   void GetAdditionalMappedFilesForChildProcess(
       const base::CommandLine& command_line,
       int child_process_id,
