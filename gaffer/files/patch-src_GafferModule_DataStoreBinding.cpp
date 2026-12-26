fmt 11 and later only quote std::filesystem::path when asked to with the
`?` format specifier. Unquoted, the path makes the serialisation used to
copy and paste DataStore nodes invalid Python.

--- src/GafferModule/DataStoreBinding.cpp.orig	2026-12-23 23:42:09 UTC
+++ src/GafferModule/DataStoreBinding.cpp
@@ -184,7 +184,7 @@ class DataStoreSerialiser : public NodeS
 			}
 
 			mySerial = fmt::format(
-				"{}._loadEntries( {}, {} )\n", identifier, entriesRepr,
+				"{}._loadEntries( {}, {:?} )\n", identifier, entriesRepr,
 				std::filesystem::path( scriptNode->fileNamePlug()->getValue() )
 			);
 		}
