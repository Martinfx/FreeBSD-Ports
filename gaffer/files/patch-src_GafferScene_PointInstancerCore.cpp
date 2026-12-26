--- src/GafferScene/PointInstancerCore.cpp.orig	2026-12-23 23:42:09 UTC
+++ src/GafferScene/PointInstancerCore.cpp
@@ -140,7 +140,8 @@ struct TypedContextVariableCreator : pub
 
 	string format( size_t pointIndex ) const override
 	{
-		return safeFormat( m_indexedView[pointIndex] );
+		// `static_cast` needed to avoid the `vector<bool>` fiasco.
+		return safeFormat( static_cast<T>( m_indexedView[pointIndex] ) );
 	}
 
 	private :
