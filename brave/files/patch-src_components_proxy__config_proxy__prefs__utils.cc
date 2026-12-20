--- src/components/proxy_config/proxy_prefs_utils.cc.orig	2026-12-13 22:48:31 UTC
+++ src/components/proxy_config/proxy_prefs_utils.cc
@@ -67,7 +67,7 @@ bool AreUserProxyOverrideRulesAllowed(co
                                       policy::PolicyService* policy_service) {
   CHECK(pref_service);
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   if (pref_service->GetInteger(prefs::kEnableProxyOverrideRulesForAllUsers) ==
       1) {
     return true;
