--- moonray/hydra/moonray_sdr_plugins/moonrayShaderDiscovery/moduleDeps.cpp.orig	2026-12-18 00:00:00 UTC
+++ moonray/hydra/moonray_sdr_plugins/moonrayShaderDiscovery/moduleDeps.cpp
@@ -2,6 +2,8 @@
 // SPDX-License-Identifier: Apache-2.0
 
 #include "pxr/pxr.h"
+
+#ifdef PXR_PYTHON_SUPPORT_ENABLED
 #include "pxr/base/tf/registryManager.h"
 #include "pxr/base/tf/scriptModuleLoader.h"
 #include "pxr/base/tf/token.h"
@@ -22,3 +24,5 @@ TF_REGISTRY_FUNCTION(TfScriptModuleLoader) {
 }
 
 PXR_NAMESPACE_CLOSE_SCOPE
+
+#endif // PXR_PYTHON_SUPPORT_ENABLED
