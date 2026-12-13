--- src/components/enterprise/net/core/proxy_provisioning_domains_policy_handler.cc.orig	2026-12-13 22:48:31 UTC
+++ src/components/enterprise/net/core/proxy_provisioning_domains_policy_handler.cc
@@ -32,7 +32,7 @@ bool ProxyProvisioningDomainsPolicyHandl
     const policy::PolicyMap& policies,
     policy::PolicyErrorMap* errors) {
 #if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_WIN) || \
-    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS)
+    BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_IOS) || BUILDFLAG(IS_BSD)
   if (!CheckUserAffiliatedProxyPolicy(policies, policy_name(), errors)) {
     return false;
   }
