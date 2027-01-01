--- moonray/scene_rdl2/mod/python/py_scene_rdl2/py_scene_rdl2_helpers.h.orig	2026-12-18 00:00:00 UTC
+++ moonray/scene_rdl2/mod/python/py_scene_rdl2/py_scene_rdl2_helpers.h
@@ -140,8 +140,10 @@ namespace py_scene_rdl2
                           "Type ConstIterator must be a Constant BidirectionalIterator.");
 
         // 2) Only a std::map<T, U>::const_iterator is acceptable.
+#ifdef __GLIBCXX__ // libc++ has other iterators for std::map<const T, U>
         static_assert(std::is_same<ConstIterToMap_t<ConstIterator>, ConstIterator>::value,
                       "Type ConstIterator must be of type std::map<T, U>::const_iterator.");
+#endif
 
         //-----------------------------------------
 
@@ -672,8 +674,10 @@ namespace py_scene_rdl2
                               "Type ConstIterator must be a Constant BidirectionalIterator.");
 
             // 2) Only a std::map<T, U>::const_iterator is acceptable.
+#ifdef __GLIBCXX__ // libc++ has other iterators for std::map<const T, U>
             static_assert(std::is_same<ConstIterToMap_t<ConstIterator>, ConstIterator>::value,
                           "Type ConstIterator must be of type std::map<T, U>::const_iterator.");
+#endif
 
             //-----------------------------------------
 
