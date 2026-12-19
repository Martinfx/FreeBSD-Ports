--- src/chrome/browser/ui/views/data_sharing/collaboration_controller_delegate_desktop.h.orig	2026-12-13 22:48:31 UTC
+++ src/chrome/browser/ui/views/data_sharing/collaboration_controller_delegate_desktop.h
@@ -80,7 +80,7 @@ class CollaborationControllerDelegateDes
       std::optional<data_sharing::mojom::GroupActionProgress> progress);
 
   void ShowErrorDialog(const ErrorInfo& error);
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   void MaybeShowSignInUiForHistorySyncOptin();
 #endif
   void MaybeShowSignInAndSyncUi();
