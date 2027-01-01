--- arras/arras4_core/arras4_core_impl/lib/execute/process_utils.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/lib/execute/process_utils.cc
@@ -10,6 +10,13 @@
 #include <dirent.h>
 #include <fstream>
 
+#ifdef __FreeBSD__
+#include <sys/types.h>
+#include <sys/sysctl.h>
+#include <sys/user.h>
+#include <vector>
+#endif
+
 namespace arras4 {
     namespace impl {
 
@@ -38,6 +45,15 @@ get_file_contents(const std::string& filename)
 
 int countProcessGroupMembers(pid_t aPgid)
 {
+#ifdef __FreeBSD__
+    int mib[4] = { CTL_KERN, KERN_PROC, KERN_PROC_PGRP, aPgid };
+    size_t len = 0;
+    if (sysctl(mib, 4, nullptr, &len, nullptr, 0) != 0) return 0;
+    std::vector<struct kinfo_proc> procs(len / sizeof(struct kinfo_proc) + 16);
+    len = procs.size() * sizeof(struct kinfo_proc);
+    if (sysctl(mib, 4, procs.data(), &len, nullptr, 0) != 0) return 0;
+    return static_cast<int>(len / sizeof(struct kinfo_proc));
+#else
     struct dirent* result = NULL;
     struct dirent entry;
 
@@ -88,6 +104,7 @@ int countProcessGroupMembers(pid_t aPgid)
     closedir(dir);
 
     return memberCount;
+#endif
 }
 
 bool doesProcessGroupHaveMembers(pid_t aPgid)
