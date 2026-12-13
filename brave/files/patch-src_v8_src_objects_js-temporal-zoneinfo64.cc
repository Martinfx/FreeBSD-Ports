--- src/v8/src/objects/js-temporal-zoneinfo64.cc.orig	2026-12-13 22:48:31 UTC
+++ src/v8/src/objects/js-temporal-zoneinfo64.cc
@@ -18,7 +18,7 @@
 #ifdef V8_INTL_SUPPORT
 #if !defined(V8_ENABLE_TEMPORAL_SYSTEMICU) && !defined(USING_SYSTEM_ICU)
 // ICU internal header file
-#include "udatamem.h"
+#include "../../third_party/icu/source/common/udatamem.h"
 #else
 /**
  * Shadow definition of UDataMemory
