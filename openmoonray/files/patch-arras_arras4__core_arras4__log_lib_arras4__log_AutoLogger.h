--- arras/arras4_core/arras4_log/lib/arras4_log/AutoLogger.h.orig	2026-12-18 00:00:00 UTC
+++ arras/arras4_core/arras4_log/lib/arras4_log/AutoLogger.h
@@ -7,7 +7,12 @@
 #include "Logger.h"
 
 #include <iostream>
+#ifdef __GLIBCXX__
 #include <ext/stdio_filebuf.h>
+#else
+#include <streambuf>
+#include <unistd.h>
+#endif
 
 // Create an instance of AutoLogger to redirect stdout and stderr into
 // a logger
@@ -16,6 +21,33 @@ namespace arras4 {
  
         class OutputCapture;
 
+#ifdef __GLIBCXX__
+using FdBuf = __gnu_cxx::stdio_filebuf<char>;
+#else
+// Unbuffered output to a file descriptor, libc++ has no stdio_filebuf
+class FdBuf : public std::streambuf {
+public:
+    FdBuf(int fd, std::ios_base::openmode) : mFd(fd) {}
+protected:
+    int_type overflow(int_type c) override {
+        if (traits_type::eq_int_type(c, traits_type::eof())) return traits_type::not_eof(c);
+        const char ch = traits_type::to_char_type(c);
+        return xsputn(&ch, 1) == 1 ? c : traits_type::eof();
+    }
+    std::streamsize xsputn(const char* s, std::streamsize n) override {
+        std::streamsize done = 0;
+        while (done < n) {
+            const ssize_t len = ::write(mFd, s + done, static_cast<size_t>(n - done));
+            if (len <= 0) break;
+            done += len;
+        }
+        return done;
+    }
+private:
+    int mFd;
+};
+#endif
+
 /**
  *\brief Redirects stdout and stderr into a logger.
  *
@@ -45,10 +77,10 @@ private:
 
     Logger& mLogger;
     OutputCapture* mStderr;
-    __gnu_cxx::stdio_filebuf<char>* mErrBuf;
+    FdBuf* mErrBuf;
     std::ostream* mErrStream;
     OutputCapture* mStdout;
-    __gnu_cxx::stdio_filebuf<char>* mOutBuf;
+    FdBuf* mOutBuf;
     std::ostream* mOutStream;
 };
 
