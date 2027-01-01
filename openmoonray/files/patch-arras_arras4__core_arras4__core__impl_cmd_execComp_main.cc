--- arras/arras4_core/arras4_core_impl/cmd/execComp/main.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/cmd/execComp/main.cc
@@ -20,7 +20,9 @@
 #include <iostream>
 
 #ifdef PLATFORM_LINUX
+#ifndef __FreeBSD__
     #include <linux/oom.h> // OOM_SCORE_ADJ_MAX
+#endif
     #include <arras4_log/AutoLogger.h>
 #endif
 
@@ -40,6 +42,7 @@ namespace bpo = boost::program_options;
 #ifdef PLATFORM_LINUX
 void adjustOomScore()
 {
+#ifndef __FreeBSD__ // has no score, only protect(1), which executors don't get
     // we set the "out of memory" score as high as possible so that,
     // if memory runs out, Linux kills the executor(s) in preference
     // to the node itself. TODO : verify that this based on valid assumptions
@@ -51,6 +54,7 @@ void adjustOomScore()
                     "Unable to adjust out of memory (oom) process settings, due to a write exception: " <<
                     std::string(e.what()));
     }
+#endif
 }
 #endif
 
