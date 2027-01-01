--- arras/arras4_core/arras4_core_impl/lib/execute/Process.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_core_impl/lib/execute/Process.cc
@@ -14,7 +14,7 @@
 #include <sys/stat.h>
 #include <signal.h>
 
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     extern char** environ;
 #endif
 
@@ -37,7 +37,7 @@ getErrorString(int aErrno)
 {
     char buffer[1024];
     buffer[0] = 0;
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     int err = strerror_r(aErrno, buffer, sizeof(buffer));
     return std::string(buffer);
 #else
@@ -432,7 +432,7 @@ void Process::doExec(const SpawnArgs& args)
     cenv[envVec.size()] = nullptr;
 
     // and exec program
-#ifdef PLATFORM_APPLE
+#if defined(PLATFORM_APPLE) || defined(__FreeBSD__)
     environ = cenv;
     execvp(args.program.c_str(),cargs);
 #else
