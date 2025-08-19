cmake_minimum_required(VERSION 3.31)
project(lucid_core)

add_library(lucid_core src/LDatabase/LDataType.cpp)

target_include_directories(lucid_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)

target_link_libraries(lucid_core PUBLIC betterIO)
add_subdirectory(shared/)

enable_testing()

add_subdirectory(tests/)
