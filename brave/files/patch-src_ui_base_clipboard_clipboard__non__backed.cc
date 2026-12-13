--- src/ui/base/clipboard/clipboard_non_backed.cc.orig	2026-12-13 22:48:31 UTC
+++ src/ui/base/clipboard/clipboard_non_backed.cc
@@ -474,7 +474,7 @@ ClipboardNonBacked::ClipboardNonBacked()
   // so create internal clipboards for platform supported clipboard buffers.
   constexpr ClipboardBuffer kClipboardBuffers[] = {
       ClipboardBuffer::kCopyPaste,
-#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_FUCHSIA)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_FUCHSIA) || BUILDFLAG(IS_BSD)
       ClipboardBuffer::kSelection,
 #endif
 #if BUILDFLAG(IS_MAC)
