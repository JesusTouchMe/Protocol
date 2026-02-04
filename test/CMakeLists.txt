cmake_minimum_required(VERSION 3.29)

set(SOURCES
    main.cpp
)

set(HEADERS)

source_group(TREE ${PROJECT_SOURCE_DIR} FILES ${SOURCES} ${HEADERS})

add_executable(Protocol-test ${SOURCES} ${HEADERS})

target_link_libraries(Protocol-test PUBLIC Protocol::shared)

target_compile_features(Protocol-test PUBLIC c_std_17 cxx_std_20)

set_target_properties(Protocol-test PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF

    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

add_custom_command(TARGET Protocol-test POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_FILE:Protocol-shared>
    $<TARGET_FILE_DIR:Protocol-test>
)