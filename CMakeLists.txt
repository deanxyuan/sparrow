cmake_minimum_required(VERSION 3.13)

file(STRINGS "${CMAKE_SOURCE_DIR}/VERSION" SPARROW_VERSION LIMIT_COUNT 1)
string(REGEX MATCH "^([0-9]+)\\.([0-9]+)\\.([0-9]+)" _ "${SPARROW_VERSION}")
set(SPARROW_VERSION_MAJOR "${CMAKE_MATCH_1}")
set(SPARROW_VERSION_MINOR "${CMAKE_MATCH_2}")
set(SPARROW_VERSION_PATCH "${CMAKE_MATCH_3}")

project(sparrow VERSION ${SPARROW_VERSION} LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED OFF)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COMPRESSION "Enable zlib compression module" OFF)
option(BUILD_TESTS "Build unit tests" OFF)

if(WIN32)
    set(BUILD_SHARED_LIBRARY OFF)
    message(STATUS "Windows: forcing static library")
else()
    option(BUILD_SHARED_LIBRARY "Build sparrow shared library" ON)
endif()

include(TestBigEndian)
test_big_endian(IsBigEndian)

# ============================================================================
# Library sources (flat)
# ============================================================================

# Platform-specific file implementations
if(WIN32)
    list(APPEND SPARROW_FS_SOURCES src/fs/file_win32.c)
else()
    list(APPEND SPARROW_FS_SOURCES src/fs/file_posix.c)
endif()

set(SPARROW_SOURCES
    src/args.cc
    src/base64.cc
    src/config.cc
    src/format.cc
    src/json.c
    src/logging.cc
    src/path.cc
    src/sysinfo.cc
    src/time.cc
    src/types.c
    src/url.cc
    src/uuid.cc

    # filesystem
    src/fs/file.cc
    ${SPARROW_FS_SOURCES}

    # hashing
    src/hash/crc16.c
    src/hash/crc32.c
    src/hash/md5.c
    src/hash/murmur_hash.c
    src/hash/sha1.c
    src/hash/sha256.c
)

if(ENABLE_COMPRESSION)
    find_package(ZLIB REQUIRED)
    list(APPEND SPARROW_SOURCES src/compression.cc)
    message(STATUS "compression module enabled")
else()
    message(STATUS "compression module disabled (-DENABLE_COMPRESSION=ON)")
endif()

# ============================================================================
# Library target
# ============================================================================

if(BUILD_SHARED_LIBRARY)
    add_library(sparrow SHARED ${SPARROW_SOURCES})
else()
    add_library(sparrow STATIC ${SPARROW_SOURCES})
endif()

target_include_directories(sparrow
    PUBLIC
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

if(${IsBigEndian})
    target_compile_definitions(sparrow PRIVATE WORDS_BIGENDIAN=1)
    message(STATUS "System is big endian")
else()
    message(STATUS "System is little endian")
endif()

if(WIN32)
    target_link_libraries(sparrow PUBLIC wsock32 ws2_32)
else()
    target_link_libraries(sparrow PUBLIC m pthread)
endif()

if(ENABLE_COMPRESSION)
    target_link_libraries(sparrow PUBLIC ZLIB::ZLIB)
    target_compile_definitions(sparrow PRIVATE SPARROW_HAS_COMPRESSION=1)
endif()

target_compile_definitions(sparrow
    PRIVATE
        SPARROW_VERSION_MAJOR=${SPARROW_VERSION_MAJOR}
        SPARROW_VERSION_MINOR=${SPARROW_VERSION_MINOR}
        SPARROW_VERSION_PATCH=${SPARROW_VERSION_PATCH}
        SPARROW_VERSION="${SPARROW_VERSION}"
)

target_compile_options(sparrow PRIVATE
    $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -g>
    $<$<CXX_COMPILER_ID:MSVC>:/utf-8>
)

# ============================================================================
# Install
# ============================================================================

include(GNUInstallDirs)
install(TARGETS sparrow
    EXPORT sparrow-targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/sparrow
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
    FILES_MATCHING PATTERN "*.h"
)
install(EXPORT sparrow-targets
    FILE sparrow-targets.cmake
    NAMESPACE sparrow::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/sparrow
)

# ============================================================================
# Tests
# ============================================================================

if(BUILD_TESTS)
    enable_testing()

    function(sparrow_add_test test_file)
        get_filename_component(target_name "${test_file}" NAME_WE)
        add_executable("${target_name}"
            "${test_file}"
            "${PROJECT_SOURCE_DIR}/test/util/testutil.cc"
        )
        target_include_directories("${target_name}" PRIVATE
            "${PROJECT_SOURCE_DIR}"
            "${PROJECT_SOURCE_DIR}/include"
        )
        find_package(Threads REQUIRED)
        target_link_libraries("${target_name}" PRIVATE sparrow Threads::Threads)
        add_test(NAME "${target_name}" COMMAND "${target_name}")
    endfunction()

    file(GLOB SPARROW_TEST_SOURCES "${PROJECT_SOURCE_DIR}/test/test_*.cc")
    foreach(test_file ${SPARROW_TEST_SOURCES})
        sparrow_add_test("${test_file}")
    endforeach()
endif()
