--- src/GafferSceneUI/PaintTool.cpp.orig	2026-12-23 23:42:09 UTC
+++ src/GafferSceneUI/PaintTool.cpp
@@ -1277,7 +1277,8 @@ void PaintTool::LocationCache::updateGLV
 		}
 
 		glBindBuffer( GL_ARRAY_BUFFER, m_valueBuffer->buffer() );
-		glBufferSubData( GL_ARRAY_BUFFER, 0, valueColor.size() * sizeof( float ) * 3, &(valueColor[0]) );
+		// `data()` rather than `&[0]`, because the mesh may have no vertices.
+		glBufferSubData( GL_ARRAY_BUFFER, 0, valueColor.size() * sizeof( float ) * 3, valueColor.data() );
 	}
 	else if( const FloatVectorData *valueFloatData = IECore::runTimeCast< const FloatVectorData >( valueData ) )
 	{
@@ -1291,7 +1292,7 @@ void PaintTool::LocationCache::updateGLV
 		}
 
 		glBindBuffer( GL_ARRAY_BUFFER, m_valueBuffer->buffer() );
-		glBufferSubData( GL_ARRAY_BUFFER, 0, valueFloat.size() * sizeof( float ), &(valueFloat[0]) );
+		glBufferSubData( GL_ARRAY_BUFFER, 0, valueFloat.size() * sizeof( float ), valueFloat.data() );
 	}
 	else
 	{
