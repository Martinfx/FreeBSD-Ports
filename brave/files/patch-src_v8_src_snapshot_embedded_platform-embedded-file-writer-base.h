--- src/v8/src/snapshot/embedded/platform-embedded-file-writer-base.h.orig	2026-12-13 22:48:31 UTC
+++ src/v8/src/snapshot/embedded/platform-embedded-file-writer-base.h
@@ -37,6 +37,7 @@ enum class EmbeddedTargetOs {
   kWin,
   kStarboard,
   kZOS,
+  kOpenBSD,
   kGeneric,  // Everything not covered above falls in here.
 };
 
