#----------------------------------------------------------------
# Generated CMake target import file.
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "sparrow::sparrow" for configuration ""
set_property(TARGET sparrow::sparrow APPEND PROPERTY IMPORTED_CONFIGURATIONS NOCONFIG)
set_target_properties(sparrow::sparrow PROPERTIES
  IMPORTED_LOCATION_NOCONFIG "${_IMPORT_PREFIX}/lib64/libsparrow.so"
  IMPORTED_SONAME_NOCONFIG "libsparrow.so"
  )

list(APPEND _IMPORT_CHECK_TARGETS sparrow::sparrow )
list(APPEND _IMPORT_CHECK_FILES_FOR_sparrow::sparrow "${_IMPORT_PREFIX}/lib64/libsparrow.so" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
