--- moonray/scene_rdl2/lib/common/grid_util/AffinityMapTable.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/lib/common/grid_util/AffinityMapTable.cc
@@ -1,5 +1,15 @@
 // Copyright 2025-2026 DreamWorks Animation LLC
 // SPDX-License-Identifier: Apache-2.0
+#ifdef __FreeBSD__
+// for struct semid_kernel, has to come before any header that includes these
+#define _WANT_SYSVIPC_INTERNALS
+#define _WANT_SYSVSEM_INTERNALS
+#include <sys/types.h>
+#include <sys/ipc.h>
+#include <sys/sem.h>
+#include <sys/sysctl.h>
+#endif
+
 #include "AffinityMapTable.h"
 #include "Pipe.h"
 #include "Process.h"
@@ -608,7 +618,7 @@ AffinityMapTable::genSemaphoreInitHash(const int semId) const
     return Sha1Util::hash(ostr.str());
 }
 
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
 bool
 AffinityMapTable::lockSemaphoreBlockingWithTimeout(const float timeoutSec) const
 //
@@ -619,7 +629,7 @@ AffinityMapTable::lockSemaphoreBlockingWithTimeout(const float timeoutSec) const
 //
 {
     //
-    // Unfortunately, there is no timeout control option for SysV semaphore on the Mac.
+    // Unfortunately, there is no timeout control option for SysV semaphore on the Mac and FreeBSD.
     // We will do timeout emulation by a loop with a short sleep
     //
     struct sembuf op;
@@ -973,7 +983,47 @@ Helper::crawlAllSemaphore(const int permission, // like 0644, no permission chec
 
     return true;
 }
-    
+
+#elif defined(__FreeBSD__)
+
+// static function
+bool
+Helper::crawlAllSemaphore(const int permission, // like 0644, no permission check if negative value
+                          const std::function<void(const int key,
+                                                   const int semId,
+                                                   const std::string& userName,
+                                                   const int permission,
+                                                   const unsigned nsems)>& callBack,
+                          std::string* errMsg)
+//
+// FreeBSD version
+//
+{
+    size_t len = 0;
+    std::vector<struct semid_kernel> sema;
+    if (sysctlbyname("kern.ipc.sema", nullptr, &len, nullptr, 0) == 0) {
+        sema.resize(len / sizeof(struct semid_kernel));
+        len = sema.size() * sizeof(struct semid_kernel);
+    }
+    if (sema.empty() || sysctlbyname("kern.ipc.sema", sema.data(), &len, nullptr, 0) != 0) {
+        if (errMsg) *errMsg = std::string("sysctl kern.ipc.sema failed. ") + strerror(errno);
+        return false;
+    }
+    for (size_t i = 0; i < sema.size(); ++i) {
+        const struct semid_ds& sem = sema[i].u;
+        if (!(sem.sem_perm.mode & SEM_ALLOC)) continue;
+        const int perms = sem.sem_perm.mode & 0777;
+        if (permission >= 0 && perms != permission) continue;
+        const struct passwd* pw = getpwuid(sem.sem_perm.uid);
+        callBack(static_cast<int>(sem.sem_perm.key),
+                 IXSEQ_TO_IPCID(i, sem.sem_perm),
+                 pw ? std::string(pw->pw_name) : std::to_string(sem.sem_perm.uid),
+                 perms,
+                 sem.sem_nsems);
+    }
+    return true;
+}
+
 #else // !PLATFORM_APPLE
 
 // static function
