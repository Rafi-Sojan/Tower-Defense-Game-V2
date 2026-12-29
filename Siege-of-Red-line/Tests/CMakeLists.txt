foreach(test_name IN ITEMS tower enemy entity_mechanisms)
    add_executable(${test_name}_test entities_test/${test_name}_test.cpp)
    target_include_directories(${test_name}_test PRIVATE
        "${PROJECT_SOURCE_DIR}/src/core/include"
    )
    set_target_properties(${test_name}_test PROPERTIES
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
    )
    add_test(NAME ${test_name} COMMAND ${test_name}_test)
endforeach()
