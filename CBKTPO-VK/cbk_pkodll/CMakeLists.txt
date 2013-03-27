project(cbk_pkodll)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(HEADERS Pko.h resource.h RomChip.h RomTypeDlg.h serial.h stdafx.h)
SET(SOURCES Pko.cpp RomChip.cpp RomCHipDll.cpp RomTypeDlg.cpp serial.cpp StdAfx.cpp)
SET(RESORCES RomChipDLL.rc)

add_definitions(-D_PKO_FAST -DCBKPKO_DLL -D_AFXDLL)

add_library(cbk_pkodll SHARED ${HEADERS} ${SOURCES} ${RESOURCES})
target_link_libraries (cbk_pkodll Vtvm6068_32.lib)