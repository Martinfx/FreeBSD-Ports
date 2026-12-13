--- src/chrome/browser/ui/webui/sanitized_image/sanitized_image_source.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/webui/sanitized_image/sanitized_image_source.cc
@@ -379,7 +379,7 @@ void SanitizedImageSource::OnAnimationDe
   }
 
 #if BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_LINUX)
+    BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (mojo_frames.size() > 1) {
     // The image is animated, re-encode as WebP animated image and send to
     // requester.
