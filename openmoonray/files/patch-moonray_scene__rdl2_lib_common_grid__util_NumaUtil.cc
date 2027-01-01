--- moonray/scene_rdl2/lib/common/grid_util/NumaUtil.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/grid_util/NumaUtil.cc
@@ -19,8 +19,16 @@
 #include <sys/sysctl.h>
 #include <thread>
 #else // !PLATFORM_APPLE
+#ifdef __FreeBSD__
+#include <cstring> // strerror
+#include <errno.h>
+#include <sys/param.h>
+#include <sys/cpuset.h>
+#include <sys/sysctl.h>
+#else
 #include <climits> // CHAR_BIT
 #include <linux/mempolicy.h> // MPOL_BIND
+#endif
 #endif // end of !PLATFORM_APPLE
 
 //#define DEBUG_MSG
@@ -70,7 +78,7 @@ unknownNumaIdAndThrowException(const std::string& msg, const std::string& modeSt
     throw scene_rdl2::except::RuntimeError(ostr.str());
 }
 
-#ifndef PLATFORM_APPLE
+#if !defined(PLATFORM_APPLE) && !defined(__FreeBSD__)
 std::string
 getSingleLine(const std::string& fileName, std::string& errMsg)
 {
@@ -94,7 +102,7 @@ getSingleLine(const std::string& fileName, std::string& errMsg)
 }
 #endif // end of !PLATFORM_APPLE
 
-#ifndef PLATFORM_APPLE
+#if !defined(PLATFORM_APPLE) && !defined(__FreeBSD__)
 std::vector<unsigned>
 getIdTbl(const std::string& infoFileName)
 //
@@ -125,6 +133,17 @@ getIdTbl(const std::string& infoFileName)
 
 //------------------------------------------------------------------------------------------
 
+#ifdef __FreeBSD__
+size_t
+getNumDomains()
+{
+    int domains = 0;
+    size_t len = sizeof(domains);
+    if (sysctlbyname("vm.ndomains", &domains, &len, nullptr, 0) != 0 || domains < 1) return 1;
+    return static_cast<size_t>(domains);
+}
+#endif // end of __FreeBSD__
+
 std::vector<unsigned>
 getNumaNodeIdTbl(const std::string& modeStr)
 //
@@ -140,6 +159,8 @@ getNumaNodeIdTbl(const std::string& modeStr)
     if (modeStr == "localhost") {
 #ifdef PLATFORM_APPLE
         setTbl(1); // Mac is UMA, we return single id. 
+#elif defined(__FreeBSD__)
+        setTbl(getNumDomains());
 #else // !PLATFORM_APPLE    
         constexpr const char* infoFileName = "/sys/devices/system/node/online";
         tbl = getIdTbl(infoFileName); // sorted
@@ -181,6 +202,14 @@ getLocalhostNumaNodeMemSize(const unsigned numaNodeId)
         throw scene_rdl2::except::RuntimeError(ostr.str());
     }
     return static_cast<size_t>(memSize);
+#elif defined(__FreeBSD__)
+    unsigned long memSize = 0;
+    size_t memSizeLen = sizeof(memSize);
+    if (sysctlbyname("hw.physmem", &memSize, &memSizeLen, nullptr, 0) != 0) {
+        throw scene_rdl2::except::RuntimeError(std::string("NumaUtil::getNumaNodeMemSize() hw.physmem failed. ") +
+                                               strerror(errno));
+    }
+    return memSize / getNumDomains(); // the size of each domain is not available
 #else // !PLATFORM_APPLE    
     auto getInfoFileName = [&]() {
         constexpr const char* infoFilePrefix = "/sys/devices/system/node/node";
@@ -282,6 +311,17 @@ getLocalhostNumaNodeCpuIdTbl(const unsigned numaNodeId)
         cpuIdTbl.push_back(i);
     }
     return cpuIdTbl;
+#elif defined(__FreeBSD__)
+    cpuset_t mask;
+    if (cpuset_getaffinity(CPU_LEVEL_WHICH, CPU_WHICH_DOMAIN, numaNodeId, sizeof(mask), &mask) != 0) {
+        throw scene_rdl2::except::RuntimeError(std::string("NumaUtil::getNumaNodeCpuIdTbl() failed. ") +
+                                               strerror(errno));
+    }
+    std::vector<unsigned> cpuIdTbl;
+    for (unsigned i = 0; i < CPU_SETSIZE; ++i) {
+        if (CPU_ISSET(i, &mask)) cpuIdTbl.push_back(i);
+    }
+    return cpuIdTbl;
 #else // !PLATFORM_APPLE    
     auto getInfoFileName = [&]() {
         constexpr const char* infoFilePrefix = "/sys/devices/system/node/node";
@@ -377,6 +417,11 @@ getLocalhostNumaNodeDistance(const unsigned numaNodeId)
     // We assume Mac as Single item with distance 10
     std::vector<int> distanceTbl(1,10);
     return distanceTbl;
+#elif defined(__FreeBSD__)
+    // vm.phys_locality is the ACPI SLIT table, which is not always available
+    std::vector<int> distanceTbl(getNumDomains(), 20);
+    distanceTbl[numaNodeId] = 10;
+    return distanceTbl;
 #else // !PLATFORM_APPLE    
     auto getInfoFileName = [&]() {
         constexpr const char* infoFilePrefix = "/sys/devices/system/node/node";
@@ -467,7 +512,7 @@ getNumaNodeDistance(const std::string& modeStr, const unsigned numaNodeId)
 
 //------------------------------------------------------------------------------------------
 
-#ifndef PLATFORM_APPLE
+#if !defined(PLATFORM_APPLE) && !defined(__FreeBSD__)
 long
 sysCallMBind(void* const addr,
              const unsigned long size,
@@ -483,7 +528,7 @@ sysCallMBind(void* const addr,
 }
 #endif // end !PLATFORM_APPLE
 
-#ifndef PLATFORM_APPLE
+#if !defined(PLATFORM_APPLE) && !defined(__FreeBSD__)
 void*
 numaNodeMBind(const unsigned numaNodeId,
               void* const memory,
@@ -518,7 +563,7 @@ numaNodeMBind(const unsigned numaNodeId,
 }
 #endif // end of !PLATFORM_APPLE
 
-#ifndef PLATFORM_APPLE
+#if !defined(PLATFORM_APPLE) && !defined(__FreeBSD__)
 long
 sysCallMovePages(const int pId,
                  const unsigned long count,
@@ -598,7 +643,9 @@ NumaNode::alloc(const size_t size) const
 // Might throw an exception except::RuntimeError(std::string) if an error occurs
 //
 {
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
+    // FreeBSD: memory can't be bound to a domain, but it is allocated from the
+    // domain of the CPU that touches it first
     return mmapMemory(size);
 #else // !PLATFORM_APPLE
     return numaNodeMBind(mNodeId, mmapMemory(size), size);
@@ -639,7 +686,7 @@ NumaNode::alignedFree(void* const alignedMemory, const size_t size) const
 bool
 NumaNode::isBelongMem(void* const memory, const size_t size) const
 {
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     return true; // always true
 #else // !PLATFORM_APPLE    
     const size_t pageSize = getPageSize();
@@ -814,7 +861,7 @@ NumaUtil::genActiveNumaNodeIdTblByCpuIdTbl(const std::vector<unsigned>& cpuIdTbl
 unsigned
 NumaUtil::findNumaNodeByMemAddr(void* addr)
 {
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     return 0; // return nodeId = 0
 #else // !PLATFORM_APPLE    
     int numaNodeId;
