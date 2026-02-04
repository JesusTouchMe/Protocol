cmake_minimum_required(VERSION 3.29)

include(GenerateExportHeader)

set(SOURCES
    src/channels/memory.cpp

    src/binary.cpp
    src/channel_buffer.cpp
    src/error.cpp
)

set(HEADERS
    include/Protocol/channels/memory.h

    include/Protocol/binary.h
    include/Protocol/channel.h
    include/Protocol/channel_buffer.h
    include/Protocol/error.h
    include/Protocol/packet.h
)

source_group(TREE ${PROJECT_SOURCE_DIR} FILES ${SOURCES} ${HEADERS})

add_library(Protocol-shared SHARED ${SOURCES} ${HEADERS})
add_library(Protocol-static STATIC ${SOURCES} ${HEADERS})

add_library(Protocol::shared ALIAS Protocol-shared)
add_library(Protocol::static ALIAS Protocol-static)

generate_export_header(Protocol-shared
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/Protocol/api.h
    EXPORT_MACRO_NAME PROTOCOL_EXPORT
    NO_EXPORT_MACRO_NAME PROTOCOL_NO_EXPORT
    STATIC_DEFINE PROTOCOL_STATIC_DEFINE
)

target_compile_definitions(Protocol-static PUBLIC PROTOCOL_STATIC_DEFINE)

target_include_directories(Protocol-shared PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_include_directories(Protocol-static PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)

target_compile_features(Protocol-shared PUBLIC c_std_17 cxx_std_20)

set_target_properties(Protocol-shared PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF

    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)

target_compile_features(Protocol-static PUBLIC c_std_17 cxx_std_20)

set_target_properties(Protocol-static PROPERTIES
    C_STANDARD 17
    C_STANDARD_REQUIRED ON
    C_EXTENSIONS OFF

    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
