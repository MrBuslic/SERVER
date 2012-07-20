project(ASN)
cmake_minimum_required(VERSION 2.8)

enable_language(CXX)
add_definitions(-DUNICODE -D_UNICODE -DWIN32)

add_subdirectory(ASN_Serv)
add_subdirectory(asnlibDLL)

add_dependencies(ASN_Serv asnlibDLL)
