--- moonray/scene_rdl2/lib/common/grid_util/ShmData.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/grid_util/ShmData.cc
@@ -1,5 +1,18 @@
 // Copyright 2024-2026 DreamWorks Animation LLC
 // SPDX-License-Identifier: Apache-2.0
+#ifdef __FreeBSD__
+// for struct shmid_kernel, has to come before any header that includes these
+#define _WANT_SYSVIPC_INTERNALS
+#define _WANT_SYSVSHM_INTERNALS
+#include <sys/types.h>
+#include <sys/ipc.h>
+#include <sys/shm.h>
+#include <sys/sysctl.h>
+#ifndef SHMSEG_ALLOCATED
+#define SHMSEG_ALLOCATED 0x0800 // only defined for the kernel
+#endif
+#endif
+
 #include "ShmData.h"
 
 #include "Pipe.h"
@@ -135,6 +148,44 @@ crawlAllShm(const size_t minHeaderSize,
     return true;
 }
 
+#elif defined(__FreeBSD__)
+
+bool
+crawlAllShm(const size_t minHeaderSize,
+            const int permission, // like 0644, no permission check if negative value
+            const std::function<void(const unsigned shmId,
+                                     const std::string& ownerStr,
+                                     const int permission,
+                                     const unsigned bytes)>& callBack,
+            std::string* errMsg)
+//
+// FreeBSD version
+//
+{
+    size_t len = 0;
+    std::vector<struct shmid_kernel> segs;
+    if (sysctlbyname("kern.ipc.shmsegs", nullptr, &len, nullptr, 0) == 0) {
+        segs.resize(len / sizeof(struct shmid_kernel));
+        len = segs.size() * sizeof(struct shmid_kernel);
+    }
+    if (segs.empty() || sysctlbyname("kern.ipc.shmsegs", segs.data(), &len, nullptr, 0) != 0) {
+        if (errMsg) *errMsg = std::string("sysctl kern.ipc.shmsegs failed. ") + strerror(errno);
+        return false;
+    }
+    for (size_t i = 0; i < segs.size(); ++i) {
+        const struct shmid_ds& shm = segs[i].u;
+        if (!(shm.shm_perm.mode & SHMSEG_ALLOCATED)) continue;
+        const int perms = shm.shm_perm.mode & 0777;
+        if (shm.shm_segsz < minHeaderSize || (permission >= 0 && perms != permission)) continue;
+        const struct passwd* pw = getpwuid(shm.shm_perm.uid);
+        callBack(static_cast<unsigned>(IXSEQ_TO_IPCID(i, shm.shm_perm)),
+                 pw ? std::string(pw->pw_name) : std::to_string(shm.shm_perm.uid),
+                 perms,
+                 static_cast<unsigned>(shm.shm_segsz));
+    }
+    return true;
+}
+
 #else // !PLATFORM_APPLE
     
 bool
@@ -591,6 +642,7 @@ ShmDataManager::constructNewShm(const size_t memSize,
         throw(ostr.str()); 
     }
     accessSetupShm(shmId, 0, false); // read/write access
+    setExactShmSize(memSize);
 
     std::cerr << "=====>>>>> ShmDataManager"
               << " shmId:" << shmId
@@ -682,6 +734,7 @@ ShmDataManager::constructNewShmByKey(const std::string& keyStr,
         flag = false;
     }
     accessSetupShm(shmId, 0, false); // read/write access
+    setExactShmSize(memSize);
 
     std::cerr << "=====>>>>> ShmDataManager"
               << " keyStr:" << keyStr
@@ -713,6 +766,7 @@ ShmDataManager::accessSetupShmByKey(const std::string& keyStr,
     }
 
     accessSetupShm(shmId, 0, false); // read/write access
+    setExactShmSize(memSize);
 }
 
 // static function
