--- src/chrome/browser/password_manager/remote_actor/remote_actor_credential_sharing_impl.cc.orig	2026-12-16 21:20:48 UTC
+++ src/chrome/browser/password_manager/remote_actor/remote_actor_credential_sharing_impl.cc
@@ -57,7 +57,7 @@
 #include "url/origin.h"
 
 #if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || \
-    BUILDFLAG(IS_CHROMEOS)
+    BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
 #include "components/password_manager/core/browser/password_manager_blocklist_policy.h"
 #include "components/policy/core/browser/url_list/url_blocklist_manager.h"
 #endif
@@ -138,7 +138,7 @@ chrome::mojom::SaveAgentPasswordResult 
 bool IsUrlDisallowedByPasswordManagerBlocklist(Profile* profile,
                                                const GURL& url) {
 #if BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || BUILDFLAG(IS_LINUX) || \
-    BUILDFLAG(IS_CHROMEOS)
+    BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_BSD)
   CHECK(profile);
   PrefService* prefs = profile->GetPrefs();
   CHECK(prefs);
