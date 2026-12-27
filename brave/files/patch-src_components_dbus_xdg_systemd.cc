--- src/components/dbus/xdg/systemd.cc.orig	2026-12-16 21:20:48 UTC
+++ src/components/dbus/xdg/systemd.cc
@@ -357,6 +357,9 @@ std::string EscapeSystemdUnitName(std::
 
 std::vector<pid_t> GetDescendantsOutsideCgroup(const base::FilePath& proc_dir,
                                                pid_t root) {
+#if BUILDFLAG(IS_BSD)
+  return {};
+#else
   std::string root_cgroup;
   if (!base::ReadFileToString(
           proc_dir.Append(base::NumberToString(root)).Append("cgroup"),
@@ -397,6 +400,7 @@ std::vector<pid_t> GetDescendantsOutsid
     }
   }
   return result;
+#endif
 }
 
 void SetSystemdScopeUnitNameForXdgPortal(dbus::Bus* bus,
