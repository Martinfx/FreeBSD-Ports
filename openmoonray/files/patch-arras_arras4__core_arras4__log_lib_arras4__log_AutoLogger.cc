--- arras/arras4_core/arras4_log/lib/arras4_log/AutoLogger.cc.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_log/lib/arras4_log/AutoLogger.cc
@@ -218,12 +218,12 @@ AutoLogger::init()
     mStderr = new OutputCapture(stderr, "stderr ", mLogger,Logger::Level::LOG_ERROR);
 
     // get logging to use the alternate stderr to avoid an infinite loop
-    mErrBuf =  new __gnu_cxx::stdio_filebuf<char>(fileno(mStderr->getDuplicate()), std::ios::out);
+    mErrBuf =  new FdBuf(fileno(mStderr->getDuplicate()), std::ios::out);
     mErrStream = new std::ostream(mErrBuf);
     mLogger.setErrStream(mErrStream);
 
     mStdout = new OutputCapture(stdout, "stdout ", mLogger, Logger::Level::LOG_INFO);
-    mOutBuf =  new __gnu_cxx::stdio_filebuf<char>(fileno(mStdout->getDuplicate()), std::ios::out);
+    mOutBuf =  new FdBuf(fileno(mStdout->getDuplicate()), std::ios::out);
     mOutStream = new std::ostream(mOutBuf);
     mLogger.setOutStream(mOutStream);
 
