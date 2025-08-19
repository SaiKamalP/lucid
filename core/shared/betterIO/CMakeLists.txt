add_library(betterIO INTERFACE)

target_include_directories(betterIO INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include/)

add_subdirectory(tests/)
