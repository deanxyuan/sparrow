cmake_minimum_required(VERSION 3.13)
project(sparrow VERSION 1.0.0 LANGUAGES C CXX)

# This project can use C11, but will gracefully decay down to C89.
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)
set(CMAKE_C_EXTENSIONS OFF)

# This project requires C++11.
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

aux_source_directory(${PROJECT_SOURCE_DIR}/src/base64 SP_BASE64_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/src/date SP_DATE_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/src/hash SP_HASH_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/src/os SP_OS_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/src/json SP_JSON_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/src/sha SP_SHA_SRC)
aux_source_directory(${PROJECT_SOURCE_DIR}/src/strings SP_STRINGS_SRC)

add_library(sparrow STATIC "")

target_sources(sparrow
PRIVATE
    ${SP_BASE64_SRC}
    ${SP_DATE_SRC}
    ${SP_HASH_SRC}
    ${SP_OS_SRC}
    ${SP_JSON_SRC}
    ${SP_SHA_SRC}
    ${SP_STRINGS_SRC}
)

target_include_directories(sparrow
PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}
)

target_compile_options(sparrow
PRIVATE
    -Wall
    -g
)

add_executable(test "")
target_sources(test
PRIVATE
    ${PROJECT_SOURCE_DIR}/test/main.cc
)

target_include_directories(test
PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(test
PRIVATE
    sparrow
)

target_compile_options(test
PRIVATE
    -Wall
    -g
)
