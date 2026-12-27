--- src/chrome/browser/glic/glic_provider_spec_impl.cc.orig	2026-12-16 21:20:48 UTC
+++ src/chrome/browser/glic/glic_provider_spec_impl.cc
@@ -206,7 +206,7 @@ class GeminiGlicProviderSpec final : pu
       case GlicFeature::kCaptureRegion:
         return base::FeatureList::IsEnabled(features::kGlicCaptureRegion);
       case GlicFeature::kFirstRunShowcase:
-#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_WIN) || BUILDFLAG(IS_MAC) || BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
         return base::FeatureList::IsEnabled(
             features::kFirstRunFeatureShowcaseGeminiStep);
 #else
