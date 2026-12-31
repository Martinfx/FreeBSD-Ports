--- src/plugins/intel_gpu/src/plugin/custom_layer.cpp.orig	2026-11-27 08:42:13 UTC
+++ src/plugins/intel_gpu/src/plugin/custom_layer.cpp
@@ -254,7 +254,7 @@
 #ifdef _WIN32
     char path[MAX_PATH];
     char* abs_path_ptr = _fullpath(path, configFile.c_str(), MAX_PATH);
-#elif defined(__linux__) || defined(__APPLE__)
+#elif defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__)
     char path[PATH_MAX];
     char* abs_path_ptr = realpath(configFile.c_str(), path);
 #else
