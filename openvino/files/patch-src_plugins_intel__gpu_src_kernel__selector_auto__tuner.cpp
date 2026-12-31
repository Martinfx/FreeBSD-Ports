--- src/plugins/intel_gpu/src/kernel_selector/auto_tuner.cpp.orig	2026-11-27 08:42:13 UTC
+++ src/plugins/intel_gpu/src/kernel_selector/auto_tuner.cpp
@@ -235,7 +235,7 @@
     GetModuleFileName(hm, module_path, sizeof(module_path));
     std::string bin_path(module_path);
     path = bin_path.substr(0, bin_path.find_last_of("\\")) + "\\cache.json";
-#elif defined(__linux__) || defined(__APPLE__)
+#elif defined(__linux__) || defined(__APPLE__) || defined(__FreeBSD__)
     const char* device_info_failed_msg = "Device lookup failed";
     Dl_info dl_info;
     dladdr((void*)(device_info_failed_msg), &dl_info);  // NOLINT
