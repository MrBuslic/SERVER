project(Common_lib)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(SOURCES Tools.cpp err.cpp Rom/AdrForm.cpp Rom/cs.cpp Rom/interval.cpp Rom/model.cpp Rom/segment.cpp Rom/Settings.cpp)
SET(HEADERS Tools.h err.h Rom/cs.h Rom/defs.h Rom/interval.h Rom/model.h Rom/segment.h Rom/Settings.h Lib/err_ID.h)

add_definitions(-D_AFXDLL)

add_library(Common_lib STATIC ${HEADERS} ${SOURCES}) 