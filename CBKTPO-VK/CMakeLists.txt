project(CMTPOVK)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)

add_subdirectory(cbk_pkodll)
add_subdirectory(CBKFlash)
add_subdirectory(Common_lib)

add_dependencies(CBKFlash cbk_pkodll Common_lib)