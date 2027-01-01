--- cmake_modules/cmake/OMR_Platform.cmake.orig	2026-12-18 00:00:00 UTC
+++ cmake_modules/cmake/OMR_Platform.cmake
@@ -5,12 +5,12 @@
 # Convenience variables for checking the platform
 # ================================================
 
-set(UnixPlatforms Linux Darwin)
+set(UnixPlatforms Linux FreeBSD Darwin)
 if(CMAKE_SYSTEM_NAME IN_LIST UnixPlatforms)
     set(IsUnixPlatform TRUE)
 endif()
 
-set(LinuxPlatforms Linux)
+set(LinuxPlatforms Linux FreeBSD) # FreeBSD takes the Linux code paths
 if(CMAKE_SYSTEM_NAME IN_LIST LinuxPlatforms)
     set(IsLinuxPlatform TRUE)
 endif()
@@ -83,8 +83,11 @@ if(IsDarwinPlatform)
 else() # Linux/Windows
     set(GLOBAL_CPP_FLAGS __AVX__)
     set(GLOBAL_LINK_FLAGS "-Wl,--enable-new-dtags")
-    set(GLOBAL_INSTALL_RPATH "$ORIGIN" "$ORIGIN/../lib64" "${COMPILER_LIBRARY_DIR}")
+    set(GLOBAL_INSTALL_RPATH "$ORIGIN" "$ORIGIN/../lib" "${COMPILER_LIBRARY_DIR}")
     set(GLOBAL_ISPC_INSTRUCTION_SETS avx2-i32x8)
+    if(CMAKE_SYSTEM_NAME STREQUAL FreeBSD)
+        set(GLOBAL_ISPC_FLAGS -D__FreeBSD__) # for the headers shared with C++
+    endif()
 endif()
 
 # ================================================
