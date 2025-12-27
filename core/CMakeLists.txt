cmake_minimum_required(VERSION 3.31)
project(lucid_core)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_C_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS False)

add_subdirectory(shared/)

add_library(lDatabase src/LDatabase/LDataType.cpp)
target_include_directories(lDatabase
                           PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)

target_link_libraries(lDatabase PUBLIC betterIO)

add_library(
  lucid_core
  ./src/data/LNotebookData.cpp ./src/data/LSectionData.cpp
  ./src/data/LPageData.cpp ./src/data/LSectionMetadata.cpp
  ./src/data/LPageMetadata.cpp ./src/data/drawables/LDrawableData.cpp)

target_link_libraries(lucid_core PUBLIC betterIO lRenderer lDatabase)
target_include_directories(lucid_core
                           PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/)

enable_testing()

add_subdirectory(tests/)
