--- arras/distributed/arras4_node/cmd/node/HardwareFeatures.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/distributed/arras4_node/cmd/node/HardwareFeatures.cc
@@ -9,7 +9,8 @@
 #include <stdlib.h>
 #include <thread>
 #include <unistd.h>
-#ifdef __APPLE__
+#if defined(__APPLE__) || defined(__FreeBSD__)
+#include <sys/types.h>
 #include <sys/sysctl.h>
 #endif
 
@@ -151,7 +152,7 @@ HardwareFeatures::getProcessorInfo(std::vector<ProcessorInfo>& aProcInfo,
 {
     aProcInfo.clear();
 
-#ifndef __APPLE__
+#if !defined(__APPLE__) && !defined(__FreeBSD__)
     for (const auto& pMap : parseProcInfo(aProcInfoFile)) {
         ProcessorInfo info;
         HardwareFeatures::ProcessorFeatures::const_iterator it;
@@ -201,7 +202,11 @@ HardwareFeatures::getProcessorInfo(std::vector<ProcessorInfo>& aProcInfo,
 
     static char name[64] = "";
     size_t len = sizeof(name);
+#ifdef __FreeBSD__
+    sysctlbyname("hw.model", name, &len, NULL, 0);
+#else
     sysctlbyname("machdep.cpu.brand_string", name, &len, NULL, 0);
+#endif
 
     info.mModelName = name; 
 
