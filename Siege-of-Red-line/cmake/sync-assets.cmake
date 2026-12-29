if(NOT IS_DIRECTORY "${ASSET_SOURCE}" OR NOT IS_DIRECTORY "${OUTPUT_DIR}" OR NOT IS_DIRECTORY "${BUILD_DIR}")
    message(FATAL_ERROR "Asset source, output directory, or build directory is missing")
endif()

get_filename_component(source "${ASSET_SOURCE}" REALPATH)
get_filename_component(build "${BUILD_DIR}" REALPATH)
get_filename_component(output "${OUTPUT_DIR}" REALPATH)
set(destination "${output}/assets")

if(IS_SYMLINK "${destination}")
    message(FATAL_ERROR "The output assets directory must not be a symbolic link")
endif()
get_filename_component(destination "${destination}" REALPATH)
file(RELATIVE_PATH from_build "${build}" "${destination}")
file(RELATIVE_PATH from_destination "${destination}" "${source}")
file(RELATIVE_PATH from_source "${source}" "${destination}")
if(IS_ABSOLUTE "${from_build}" OR from_build MATCHES "^\\.\\.(/|$)" OR
   from_build STREQUAL "" OR from_build STREQUAL "." OR
   NOT (IS_ABSOLUTE "${from_destination}" OR from_destination MATCHES "^\\.\\.(/|$)") OR
   NOT (IS_ABSOLUTE "${from_source}" OR from_source MATCHES "^\\.\\.(/|$)"))
    message(FATAL_ERROR "Unsafe asset destination: ${destination}")
endif()

# The output assets directory is generated from the source assets directory.
file(REMOVE_RECURSE "${destination}")
file(COPY "${source}/" DESTINATION "${destination}")
