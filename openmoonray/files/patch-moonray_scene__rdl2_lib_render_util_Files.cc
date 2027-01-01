--- moonray/scene_rdl2/lib/render/util/Files.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/render/util/Files.cc
@@ -27,7 +27,7 @@
 #include <libgen.h>
 #include <sys/types.h>
 #include <sys/stat.h>
-#if defined(__APPLE__)
+#if defined(__APPLE__) || defined(__FreeBSD__)
      #include <sys/types.h>
      #include <sys/socket.h>
      #include <sys/uio.h>
@@ -244,7 +244,7 @@ absolutePath(const std::string& filePath, std::string relativeToPath)
 std::string
 currentWorkingDirectory()
 {
-    #if defined(__APPLE__)
+    #if defined(__APPLE__) || defined(__FreeBSD__)
     char* cwd = getcwd (NULL, 0);
     #else
     char* cwd = get_current_dir_name();
