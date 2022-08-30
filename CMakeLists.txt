cmake_minimum_required(VERSION 3.13)
project(libutils VERSION 1.0.0 LANGUAGES C CXX)

# This project can use C11, but will gracefully decay down to C89.
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)
set(CMAKE_C_EXTENSIONS OFF)

# This project requires C++11.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
aux_source_directory(${PROJECT_SOURCE_DIR}/algorithm ALGORITHM_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/date DATETIME_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/strings STRINGS_SRC)

add_executable(test "")
target_sources(test
PRIVATE
    ${PROJECT_SOURCE_DIR}/test/main.cc
    ${STRINGS_SRC}
    ${DATETIME_SRC}
    ${ALGORITHM_SRC}
)

target_include_directories(test
PRIVATE
    ${PROJECT_SOURCE_DIR}
)

target_compile_options(test
PRIVATE
    -Wall
    -g
)
