--- src/components/autofill/core/browser/webdata/payments/payments_sync_bridge_util.cc.orig	2026-12-13 22:48:31 UTC
+++ src/components/autofill/core/browser/webdata/payments/payments_sync_bridge_util.cc
@@ -1042,7 +1042,7 @@ bool AreMaskedBankAccountSupported() {
 
 bool IsBnplIssuerSupported() {
 #if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || \
-    BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID)
+    BUILDFLAG(IS_CHROMEOS) || BUILDFLAG(IS_ANDROID) || BUILDFLAG(IS_BSD)
   return base::FeatureList::IsEnabled(
       features::kAutofillEnableBuyNowPayLaterSyncing);
 #else
