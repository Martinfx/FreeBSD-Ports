PORTNAME=	openmoonray
DISTVERSIONPREFIX=	v
DISTVERSION=	2026.51.0
CATEGORIES=	graphics

MAINTAINER=	freebsd@sysctl.cz
COMMENT=	Production path tracer developed by DreamWorks Animation
WWW=		https://openmoonray.org/ \
		https://github.com/OpenMoonRay/openmoonray

LICENSE=	APACHE20
LICENSE_FILE=	${WRKSRC}/LICENSE

ONLY_FOR_ARCHS=		amd64
ONLY_FOR_ARCHS_REASON=	needs AVX2, other architectures are only supported on macOS

# CMake requires Vulkan for the targets of graphics/openusd, it is not used.
BUILD_DEPENDS=	${LOCALBASE}/include/Random123/philox.h:devel/random123 \
		ispc:devel/ispc \
		vulkan-headers>0:graphics/vulkan-headers \
		vulkan-loader>0:graphics/vulkan-loader
LIB_DEPENDS=	libboost_filesystem.so:devel/boost-libs \
		libcppunit.so:devel/cppunit \
		libcurl.so:ftp/curl \
		libembree4.so:graphics/embree \
		libfreetype.so:print/freetype2 \
		libImath.so:math/Imath \
		libjsoncpp.so:devel/jsoncpp \
		liblog4cplus.so:devel/log4cplus \
		libmicrohttpd.so:www/libmicrohttpd \
		libOpenEXR.so:graphics/openexr \
		libOpenImageDenoise.so:graphics/oidn \
		libOpenImageIO.so:graphics/openimageio \
		libopenvdb.so:misc/openvdb \
		libosdCPU.so:graphics/opensubdiv \
		libtbb.so:devel/onetbb \
		libusd_ms.so:graphics/openusd \
		libuuid.so:misc/libuuid \
		${PY_BOOST}
RUN_DEPENDS=	bash:shells/bash

# Upstream only supports the Makefile generator on Unix, Ninja stops with
# missing ISPC headers and with multiple rules for the same file.
USES=		bison cmake:noninja,testing compiler:c++17-lang gl jpeg \
		localbase:ldflags lua:54 pkgconfig python shebangfix ssl
USE_GITHUB=	yes
GH_ACCOUNT=	OpenMoonRay
# The submodules, without the Qt 5 tools (arras_render, render_profile_viewer),
# the plugins for other applications (moonray_dcc_plugins), the tests that need
# Git LFS (rats) and the optional materialx_shaders.
GH_TUPLE=	OpenMoonRay:arras4_core:0efefc9970:arras4_core/arras/arras4_core \
		OpenMoonRay:arras4_node:e5ccf1abe3:arras4_node/arras/distributed/arras4_node \
		OpenMoonRay:cmake_modules:330fe28821:cmake_modules/cmake_modules \
		OpenMoonRay:hdMoonray:8daf0bd136:hdmoonray/moonray/hydra/hdMoonray \
		OpenMoonRay:mcrt_computation:c7634e348c:mcrt_computation/moonray/moonray_arras/mcrt_computation \
		OpenMoonRay:mcrt_dataio:1083380e9b:mcrt_dataio/moonray/moonray_arras/mcrt_dataio \
		OpenMoonRay:mcrt_denoise:b3a1c12879:mcrt_denoise/moonray/mcrt_denoise \
		OpenMoonRay:mcrt_messages:263e412dba:mcrt_messages/moonray/moonray_arras/mcrt_messages \
		OpenMoonRay:minicoord:0b9ad46536:minicoord/arras/distributed/minicoord \
		OpenMoonRay:moonray:68c3dee585:moonray/moonray/moonray \
		OpenMoonRay:moonray_gui:7809e5dc1d:moonray_gui/moonray/moonray_gui \
		OpenMoonRay:moonray_sdr_plugins:bd8a0d2536:moonray_sdr_plugins/moonray/hydra/moonray_sdr_plugins \
		OpenMoonRay:moonshine:786c0088da:moonshine/moonray/moonshine \
		OpenMoonRay:moonshine_usd:754c103ac9:moonshine_usd/moonray/moonshine_usd \
		OpenMoonRay:scene_rdl2:4e4a463640:scene_rdl2/moonray/scene_rdl2
USE_GL=		gl opengl

SHEBANG_FILES=	arras/distributed/scripts/run_node \
		cmake_modules/build_scripts/ispc_dso_generate \
		moonray/hydra/hdMoonray/cmd/usd_mipmap_images/usd_mipmap_images \
		moonray/scene_rdl2/cmd/rdla_cmd/rdla_filter/rdla_filter \
		moonray/scene_rdl2/cmd/rdla_cmd/rdla_gui/rdla_gui \
		moonray/scene_rdl2/cmd/rdla_cmd/rdla_wedge/rdla_wedge

# Everything is installed into a directory of its own like upstream does: the
# programs look for the shaders (rdl2dso) next to their bin directory.
MOONRAY_ROOT=		${PREFIX}/lib/openmoonray
CMAKE_INSTALL_PREFIX=	${MOONRAY_ROOT}
CMAKE_ARGS=	-DCMAKE_INSTALL_LIBDIR:STRING=lib \
		-DBOOST_PYTHON_COMPONENT_NAME:STRING=python${PYTHON_SUFFIX} \
		-DLUA_BIN_LUA:FILEPATH=${LOCALBASE}/bin/${LUA_CMD} \
		-DLUA_BIN_LUAC:FILEPATH=${LOCALBASE}/bin/luac${LUA_VER_STR} \
		-DLUA_INCLUDE_DIR:PATH=${LUA_INCDIR} \
		-DLUA_LIBRARY:FILEPATH=${LUA_LIBDIR}/liblua-${LUA_VER}.so \
		-DMOONRAY_DEPENDENCY_PREFIX:PATH=${LOCALBASE}
# CUDA and OptiX (XPU mode) are not available on FreeBSD.
CMAKE_OFF=	BUILD_MATERIALX_SHADERS BUILD_QT_APPS BUILD_TESTING \
		MOONRAY_USE_OPTIX
# The libc++ of FreeBSD 15 aborts on &vector[0] with an empty vector, which the
# code does in many places (e.g. to write .rdlb files).
CXXFLAGS+=	-D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_NONE
LDFLAGS+=	-pthread

OPTIONS_DEFINE=		GUI
OPTIONS_DEFAULT=	GUI
OPTIONS_SUB=		yes

GUI_DESC=		Interactive viewer (moonray_gui)
GUI_LIB_DEPENDS=	libglfw.so:graphics/glfw \
			libOpenColorIO.so:graphics/opencolorio
GUI_GH_TUPLE=		ocornut:imgui:v1.92.6:imgui
GUI_CMAKE_BOOL=		BUILD_MOONRAY_GUI
GUI_CMAKE_ON=		-Dimgui_SOURCE_DIR:PATH=${WRKSRC_imgui}

SUB_FILES=	moonray pkg-message
SUB_LIST=	MOONRAY_ROOT=${MOONRAY_ROOT}

# The programs that are also available in ${PREFIX}/bin
MOONRAY_PROGRAMS=	moonray rdl2_compare rdl2_convert rdl2_json_exporter \
			rdl2_print
MOONRAY_PROGRAMS_GUI=	moonray_gui

.include <bsd.port.options.mk>

# inotify(2) for the file watching of moonray_gui, which is in base since
# FreeBSD 15.0
.if !exists(/usr/include/sys/inotify.h)
LIB_DEPENDS+=	libinotify.so:devel/libinotify
LDFLAGS+=	-Wl,--as-needed -linotify
.endif

post-patch:
# Look for the Python modules of the Python version that is used
	@${REINPLACE_CMD} -e 's|/python3\.\*|/python${PYTHON_VER}|g' \
		${WRKSRC}/scripts/setup.sh.in

post-install:
# Tests, and scripts for other systems or that need Python 2, Breakpad, Rez
# (run_minicoord) or the viewer of arras_render
.for f in arras4test breakpadProcess rdl2_migrate run_arras_render \
	run_minicoord sockTest threadPoolExecutorTest
	${RM} ${STAGEDIR}${MOONRAY_ROOT}/bin/${f}
.endfor
	${RM} -r ${STAGEDIR}${MOONRAY_ROOT}/plugin/houdini \
		${STAGEDIR}${MOONRAY_ROOT}/scripts/Rocky9 \
		${STAGEDIR}${MOONRAY_ROOT}/scripts/macOS
	${RMDIR} ${STAGEDIR}${MOONRAY_ROOT}/sessions/CMakeFiles
.for f in ${MOONRAY_PROGRAMS}
	${INSTALL_SCRIPT} ${WRKDIR}/moonray ${STAGEDIR}${PREFIX}/bin/${f}
.endfor

post-install-GUI-on:
.for f in ${MOONRAY_PROGRAMS_GUI}
	${INSTALL_SCRIPT} ${WRKDIR}/moonray ${STAGEDIR}${PREFIX}/bin/${f}
.endfor

.include <bsd.port.mk>
