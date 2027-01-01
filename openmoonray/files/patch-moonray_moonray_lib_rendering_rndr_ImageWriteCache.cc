--- moonray/moonray/lib/rendering/rndr/ImageWriteCache.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray/lib/rendering/rndr/ImageWriteCache.cc
@@ -18,7 +18,9 @@
 #include <errno.h>              // errno
 #include <fcntl.h>              // open
 #include <string.h>             // strerror
-#ifndef __APPLE__
+#ifdef __FreeBSD__
+#define malloc_trim(pad) ((void)0) // jemalloc returns unused memory by itself
+#elif !defined(__APPLE__)
 #include <malloc.h>             // malloc_trim
 #include <sys/sendfile.h>       // sendfile
 #else
@@ -528,7 +530,13 @@ ImageWriteCacheTmpFileItem::copyFile(const std::string &dstName, std::string &er
     size_t sentSize = 0;
     while (sendSize > 0) {
         off_t pos = sentSize;
+#ifdef __FreeBSD__
+        // sendfile() only writes to sockets
+        ssize_t size = copy_file_range(mTmpFileFd, &pos, dstFd, nullptr, sendSize, 0);
+        if (size == 0) break;     // end of file
+#else
         ssize_t size = sendfile(dstFd, mTmpFileFd, &pos, sendSize);
+#endif
         if (size == -1) {
             close(dstFd);
             errMsg = scene_rdl2::util::buildString("Failed tmpFile copy to destination location '",
