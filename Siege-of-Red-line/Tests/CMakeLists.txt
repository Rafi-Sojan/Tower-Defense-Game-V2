add_executable(SiegeEntityTests entities_tests.cpp)

target_include_directories(SiegeEntityTests PRIVATE
    "${PROJECT_SOURCE_DIR}/src/core/include"
)

set_target_properties(SiegeEntityTests PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

add_test(NAME entity_models COMMAND SiegeEntityTests)
