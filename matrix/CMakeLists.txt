cmake_minimum_required(VERSION 3.18)

project(
    Matrix
    VERSION 0.0.1
    DESCRIPTION "MatrixLib"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDART 17)
set(CMAKE_CXX_STANDART required ON)

set(CMAKE_BUILD_TYPE Debug)

set(MATH_USE_DOUBLE_PRECISION "Use double precision" ON)

set(sources
    src/matrix.h
    src/matrix.cpp
    
    src/export.h

    src/c/c_api.h
    src/c/c_api.cpp
)

include(GenerateExportHeader)

# Статическая библиотека
add_library(static-matrixLib STATIC ${sources})

target_include_directories(
    static-matrixLib
    PUBLIC 
    "<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
)

target_compile_definitions(
    static-matrixLib
    PUBLIC
        MATH_STATIC_DEFINE
        "$<$<BOOL:${MATH_USE_DOUBLE_PRECISION}>:MATH_DOUBLE_PREC_DEFINE>"
)


set_target_properties(static-matrixLib PROPERTIES PREFIX "")

generate_export_header(
    static-matrixLib
    EXPORT_FILE_NAME "${PROJECT_BINARY_DIR}/export_static.h"
    BASE_NAME matrixLib
)

# Динамическая библиотека
add_library(shared-matrixLib SHARED ${sources})

target_include_directories(
    shared-matrixLib
    PUBLIC 
    "<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
)

target_compile_definitions(
    shared-matrixLib
    PUBLIC
        "$<$<BOOL:${MATH_USE_DOUBLE_PRECISION}>:MATH_DOUBLE_PREC_DEFINE>"
)

set_target_properties(shared-matrixLib PROPERTIES PREFIX "")

generate_export_header(
    shared-matrixLib
    EXPORT_FILE_NAME "${PROJECT_BINARY_DIR}/export_shared.h"
    BASE_NAME matrixLib
)
# --------------->


add_executable(
    test-static-matrix
    src/test/test-static-matrix.cpp 
    )

target_include_directories(
    static-matrixLib
    PUBLIC 
    "<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
)

# Подключить к исполняемому файлу статическую библиотеку
target_link_libraries(test-static-matrix PRIVATE static-matrixLib)


add_executable(
    test-shared-matrix
    src/test/test-shared-matrix.cpp 
    )

target_include_directories(
    shared-matrixLib
    PUBLIC 
    "<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
)

# Подключить к исполняемому файлу статическую библиотеку
target_link_libraries(test-shared-matrix PRIVATE shared-matrixLib)