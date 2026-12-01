cmake_minimum_required(VERSION 4.2)
include(FetchContent)
include(CSharpUtilities)
include(CMakePackageConfigHelpers)

set(UTILPP_TAG a00243d14cf8eb9c91adf8cad92832db94ddaf08)
set(CMAKE_SYSTEM_VERSION 10.0 CACHE STRING INTERNAL FORCE)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)
set(CMAKE_DEBUG_POSTFIX d)

project(Renderer)
enable_language(CXX CSharp)
if(WIN32 AND MSVC)
	enable_language(ASM_MASM)
else()
	enable_language(ASM)
endif()
include(GNUInstallDirs)

set(FETCHCONTENT_QUIET FALSE)

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
	set(
		CMAKE_INSTALL_PREFIX
		"${CMAKE_SOURCE_DIR}/out/${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}"
		CACHE
			STRING
			"Directory to install after building"
		FORCE
	)
	set(_FIRST_CONFIGURE ON CACHE INTERNAL "Global first-configure flag")
else()
	set(_FIRST_CONFIGURE OFF CACHE INTERNAL "Global first-configure flag")
endif()

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_BINDIR})

set(MSVC_STATIC_RUNTIME TRUE)
set(SSH)

if(DEFINED MSVC_STATIC_RUNTIME AND MSVC_STATIC_RUNTIME)
	if(MSVC)
		set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
		add_definitions(-D_CRT_SECURE_NO_WARNINGS)
	endif()

	set(STATIC_CRT STATIC_CRT)
endif()

FetchContent_Declare(
	OCmakeUtil
	GIT_REPOSITORY
	https://github.com/wsw364321644/OCmakeUtil.git
	GIT_TAG
	main
)
FetchContent_MakeAvailable(OCmakeUtil)
include(ProjectImport)
include(TargetImport)
include(DirectoryLink)

find_package(WindowsDirectX REQUIRED COMPONENTS D3D12 D3DCompiler)
find_package(XInput REQUIRED)

ImportProject(PalSigslot ${SSH} TAG v1.2.3)
ImportProject(xxHash ${STATIC_CRT} STATIC ${SSH} TAG v0.8.3)
ImportProject(zstd ${STATIC_CRT} ${SSH} TAG v1.5.7)
ImportProject(ZLIB ${STATIC_CRT} STATIC ${SSH} TAG v1.3.2)
ImportProject(libuv ${STATIC_CRT} ${SSH} TAG v1.52.1)
ImportProject(SDL3 ${STATIC_CRT} ${SSH} TAG release-3.4.20)
ImportProject(imgui ${STATIC_CRT} ${SSH} TAG v1.93.0)
ImportProject(assimp ${STATIC_CRT} STATIC ${SSH} TAG v6.0.6)
ImportProject(DirectXTex ${STATIC_CRT} STATIC ${SSH} TAG may2026)
ImportProject(DirectXTK ${STATIC_CRT} STATIC ${SSH} TAG may2026)
ImportProject(glm ${STATIC_CRT} STATIC ${SSH} TAG 1.0.3)

set(UTILPP_WITH_STATIC_LIBUV OFF CACHE BOOL "" FORCE)
set(UTILPP_STATIC_CRT ${MSVC_STATIC_RUNTIME} CACHE BOOL "" FORCE)
if("${UTILPP_TAG_CACHE}" STREQUAL "${UTILPP_TAG}")
	set(UTILPP_GEN_CODE OFF CACHE BOOL "" FORCE)
else()
	set(UTILPP_TAG_CACHE ${UTILPP_TAG} CACHE INTERNAL "Last UTILPP_TAG")
	set(UTILPP_GEN_CODE ON CACHE BOOL "" FORCE)
endif()
FetchContent_Declare(
	utilpp
	GIT_REPOSITORY
	https://github.com/wsw364321644/utilpp.git
	GIT_TAG
	${UTILPP_TAG}
)
FetchContent_MakeAvailable(utilpp)

FetchContent_Declare(
	assets
	URL
	https://github.com/jpvanoosten/LearningDirectX12/releases/download/v1.1.0/Assets.7z
)
FetchContent_MakeAvailable(assets)

# Put the assets in place at configure time. install(DIRECTORY) would copy
# ~100 MB on every install; a link costs nothing.
CreateDirectoryLink(
	"${assets_SOURCE_DIR}"
	"${CMAKE_INSTALL_PREFIX}/${CMAKE_INSTALL_BINDIR}/Assets"
)

# add_subdirectory(ThirdParty/gainput)
add_subdirectory(Source)