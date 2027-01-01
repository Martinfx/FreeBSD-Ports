--- moonray/moonray_arras/mcrt_dataio/lib/share/util/SysUsage.cc.orig	2026-12-18 00:00:00 UTC
+++ moonray/moonray_arras/mcrt_dataio/lib/share/util/SysUsage.cc
@@ -5,12 +5,21 @@
 
 #include <scene_rdl2/render/util/StrUtil.h>
 
+#include <algorithm>
 #include <fstream>
 #include <iomanip>
 #include <sstream>
 #include <thread>
 
-#if !defined(__APPLE__)
+#if defined(__FreeBSD__)
+  #include <sys/types.h>
+  #include <sys/resource.h> // CPUSTATES
+  #include <sys/socket.h>
+  #include <sys/sysctl.h>
+  #include <ifaddrs.h>
+  #include <net/if.h>
+  #include <unistd.h>
+#elif !defined(__APPLE__)
   #include <sys/sysinfo.h> // sysinfo
 #else
   #include <sys/types.h>
@@ -44,7 +53,27 @@ float
 SysUsage::getCpuUsage()
 // return all CPU usage fraction 0.0~1.0, negative value is error
 {
-#if !defined(__APPLE__)
+#if defined(__FreeBSD__)
+    std::vector<long> times(mCores.size() * CPUSTATES);
+    size_t len = times.size() * sizeof(long);
+    if (sysctlbyname("kern.cp_times", times.data(), &len, nullptr, 0) != 0) return -1.0f; // error
+
+    const clock_t now = ::times(nullptr); // get current time
+    // the ticks are those of stathz, but times() uses _SC_CLK_TCK
+    struct clockinfo ci = {};
+    len = sizeof(ci);
+    sysctlbyname("kern.clockrate", &ci, &len, nullptr, 0);
+    const double scale = ci.stathz > 0 ? static_cast<double>(sysconf(_SC_CLK_TCK)) / ci.stathz : 1.0;
+    size_t total = 0;
+    for (size_t i = 0; i < mCores.size(); ++i) {
+        const long* t = &times[i * CPUSTATES];
+        const size_t ticks = static_cast<size_t>((t[CP_USER] + t[CP_NICE] + t[CP_SYS] + t[CP_INTR]) * scale);
+        mCores[i].set(now, ticks, 1.0f);
+        total += ticks;
+    }
+    mAll.set(now, total, 1.0f / mCpuTotal);
+    return mAll.getFraction();
+#elif !defined(__APPLE__)
     std::ifstream ifs("/proc/stat");
     if (!ifs) return -1.0f; // error
     
@@ -102,7 +131,12 @@ SysUsage::getCoreUsage() const
 size_t
 SysUsage::getMemTotal()
 {
-#if !defined(__APPLE__)
+#if defined(__FreeBSD__)
+    unsigned long physmem = 0;
+    size_t len = sizeof(physmem);
+    sysctlbyname("hw.physmem", &physmem, &len, nullptr, 0);
+    return physmem;
+#elif !defined(__APPLE__)
     struct sysinfo info;
     sysinfo(&info);
 
@@ -122,7 +156,14 @@ float
 SysUsage::getMemUsage()
 // return memory usage fraction 0.0~1.0
 {
-#if !defined(__APPLE__)
+#if defined(__FreeBSD__)
+    unsigned pages = 0, freePages = 0;
+    size_t len = sizeof(pages);
+    if (sysctlbyname("vm.stats.vm.v_page_count", &pages, &len, nullptr, 0) != 0 || pages == 0) return 0.0f;
+    len = sizeof(freePages);
+    sysctlbyname("vm.stats.vm.v_free_count", &freePages, &len, nullptr, 0);
+    return static_cast<float>(pages - freePages) / static_cast<float>(pages);
+#elif !defined(__APPLE__)
     struct sysinfo info;
     sysinfo(&info);
 
@@ -193,6 +234,20 @@ SysUsage::show() const
 bool
 SysUsage::getNetIO(size_t& recv, size_t& send)
 {
+#if defined(__FreeBSD__)
+    struct ifaddrs* ifs = nullptr;
+    if (getifaddrs(&ifs) != 0) return false;
+    recv = 0;
+    send = 0;
+    for (const struct ifaddrs* i = ifs; i; i = i->ifa_next) {
+        if (!i->ifa_addr || i->ifa_addr->sa_family != AF_LINK || !i->ifa_data) continue;
+        const struct if_data* data = static_cast<const struct if_data*>(i->ifa_data);
+        recv = std::max(recv, static_cast<size_t>(data->ifi_ibytes));
+        send = std::max(send, static_cast<size_t>(data->ifi_obytes));
+    }
+    freeifaddrs(ifs);
+    return true;
+#else
     auto isDevName = [](const std::string& name) {
         if (name.size() <= 1) return false;
         return (name[name.size() - 1] == ':');
@@ -228,6 +283,7 @@ SysUsage::getNetIO(size_t& recv, size_t& send)
     send = sendMax;
 
     return true;
+#endif
 }
 
 } // namespace mcrt_dataio
