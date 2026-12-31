--- thirdparty/dependencies.cmake.orig	2026-12-31 00:00:00 UTC
+++ thirdparty/dependencies.cmake
@@ -389,9 +389,9 @@
         endif()
         # only protobuf's own CONFIG package propagates Abseil, which protobuf 22 and newer requires
         find_package(Protobuf REQUIRED CONFIG)
-        # protobuf release number is the minor component: release 26 is 5.26, release 33 is 6.33.
+        # protobuf's CONFIG package version omits the C++ major: 5.29.6 is reported as 29.6.0.
         # it cannot be checked by find_package, whose version argument requires an exact major match
-        if(Protobuf_VERSION_MINOR VERSION_LESS 26)
+        if(Protobuf_VERSION_MAJOR VERSION_LESS 26 AND Protobuf_VERSION_MINOR VERSION_LESS 26)
             message(FATAL_ERROR "Protobuf 26 (5.26) or newer is required, but ${Protobuf_VERSION} is found")
         endif()
         # exported into OpenVINOConfig.cmake for static build
