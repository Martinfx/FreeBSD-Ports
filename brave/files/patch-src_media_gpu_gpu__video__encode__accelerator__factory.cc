--- src/media/gpu/gpu_video_encode_accelerator_factory.cc.orig	2026-12-13 22:48:31 UTC
+++ src/media/gpu/gpu_video_encode_accelerator_factory.cc
@@ -78,7 +78,7 @@ std::unique_ptr<VideoEncodeAccelerator>
     const gpu::GpuPreferences&,
     const gpu::GpuDriverBugWorkarounds&,
     const gpu::GPUInfo::GPUDevice&) {
-#if BUILDFLAG(IS_LINUX)
+#if BUILDFLAG(IS_LINUX) || BUILDFLAG(IS_BSD)
   if (!base::FeatureList::IsEnabled(kAcceleratedVideoEncodeLinux)) {
     return nullptr;
   }
