--- src/GafferScene/RenderController.cpp.orig	2026-12-23 23:42:09 UTC
+++ src/GafferScene/RenderController.cpp
@@ -1652,7 +1652,7 @@ void RenderController::updateInternal( c
 					IECore::Msg::Warning, "RenderController",
 					fmt::format(
 						"{} attribute edit{} required geometry to be regenerated",
-						m_failedAttributeEdits, m_failedAttributeEdits > 1 ? "s" : ""
+						m_failedAttributeEdits.load(), m_failedAttributeEdits > 1 ? "s" : ""
 					)
 				);
 				m_failedAttributeEdits = 0;
