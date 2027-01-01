--- moonray/scene_rdl2/lib/common/grid_util/ShmData.h.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/grid_util/ShmData.h
@@ -10,6 +10,7 @@
 #include <functional>
 #include <string>
 #include <sys/types.h> // uid_t, gid_t
+#include <unistd.h> // getpagesize()
 
 namespace scene_rdl2 {
 namespace grid_util {
@@ -242,6 +243,16 @@ protected:
 
     void constructNewShm(const size_t memSize,
                          const int permission); // throw an exception(std::string) if error
+    // FreeBSD rounds the size of a segment up to the page size. Use the exact size
+    // if that is the reason for the difference.
+    void setExactShmSize(const size_t size)
+    {
+#ifdef __FreeBSD__
+        const size_t pageSize = static_cast<size_t>(getpagesize());
+        if ((size + pageSize - 1) / pageSize * pageSize == mShmSize) mShmSize = size;
+#endif
+    }
+
     void accessSetupShm(const int shmId,
                         const size_t minDataSize,
                         const bool readOnlyAccess); // throw an exception(std::string) if error
