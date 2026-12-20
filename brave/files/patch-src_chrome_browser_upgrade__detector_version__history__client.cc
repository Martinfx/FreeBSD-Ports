--- src/chrome/browser/upgrade_detector/version_history_client.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/upgrade_detector/version_history_client.cc
@@ -178,7 +178,7 @@ GURL GetVersionReleasesUrl(base::Version
 #define CURRENT_PLATFORM "win"
 #endif
 
-#elif BUILDFLAG(IS_LINUX)
+#elif BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
 
 #define CURRENT_PLATFORM "linux"
 
