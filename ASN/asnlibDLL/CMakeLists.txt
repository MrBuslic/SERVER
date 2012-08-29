project(asnlibDLL)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

SET(HEADERS asnlibDLL.h estk.h targetver.h)
SET(SOURCES asnlibDLL.cpp dllmain.cpp estk_f.cpp)

add_library(asnlibDLL SHARED ${HEADERS} ${SOURCES})

set_target_properties(asnlibDLL PROPERTIES COMPILE_FLAGS "/EHa" )
