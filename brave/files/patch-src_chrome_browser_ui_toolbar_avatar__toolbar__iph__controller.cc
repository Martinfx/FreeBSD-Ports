--- src/chrome/browser/ui/toolbar/avatar_toolbar_iph_controller.cc.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/toolbar/avatar_toolbar_iph_controller.cc
@@ -107,7 +107,7 @@ void AvatarToolbarIphController::MaybeSh
 }
 
 void AvatarToolbarIphController::MaybeShowSupervisedUserProfileSignInIPHImpl() {
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (!ShouldShowAvatarToolbarIPH()) {
     return;
   }
