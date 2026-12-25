--- src/third_party/leveldatabase/env_chromium.cc.orig	2026-12-16 21:20:48 UTC
+++ src/third_party/leveldatabase/env_chromium.cc
@@ -338,7 +338,8 @@ ChromiumWritableFile::ChromiumWritableF
 
 Status ChromiumWritableFile::SyncParent() {
   TRACE_EVENT0("leveldb", "SyncParent");
-#if defined(OS_POSIX) || defined(OS_FUCHSIA)
+// pledge violation (directory passed as fd)
+#if (defined(OS_POSIX) || defined(OS_FUCHSIA)) && !defined(OS_OPENBSD)
   FilePath path = FilePath::FromUTF8Unsafe(parent_dir_);
   FileErrorOr<base::File> result = filesystem_->OpenFile(
       path, base::File::FLAG_OPEN | base::File::FLAG_READ);
