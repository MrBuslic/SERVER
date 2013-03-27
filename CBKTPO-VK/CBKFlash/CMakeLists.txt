project(CBKFlash)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(HEADERS targetver.h Rom.h Resource.h globals.h CBKFlash.h stdafx.h)
SET(SOURCES Rom.cpp CBKFlash.cpp stdAfx.cpp)
SET(RESORCES CBKFlash.rc)

# ADD_KPA_COMPONENTS(ROM)
include_directories(../Common/Rom)
# include_directories(${KPA_COMPONENTS_INCLUDE})


add_definitions(-D_AFXDLL -DCBKFLASH_DLL)

add_library(CBKFlash SHARED ${HEADERS} ${SOURCES} ${RESOURCES} ${KPA_COMPONENTS_SOURCES} CBKFlash.def)
target_link_libraries (CBKFlash cbk_pkodll.lib Common_lib.lib)