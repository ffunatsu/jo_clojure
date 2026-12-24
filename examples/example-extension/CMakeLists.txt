cmake_minimum_required (VERSION 3.12.0)
project (example_extension CXX)

set(CMAKE_CXX_STANDARD 23)

add_library(example_extension SHARED "example_extension.cpp")
target_include_directories(example_extension PRIVATE "../../include")

if(MSYS)
    set(IS_UNIX 1)
    set(IS_MSYS 1)
elseif(MINGW)
    set(IS_UNIX 1)
    set(IS_MSYS 1)
elseif(CMAKE_SYSTEM_NAME STREQUAL "MSYS")
    set(IS_UNIX 1)
elseif(WIN32)
    set(IS_UNIX 0)
    set(IS_WIN 1)
else()
    set(IS_UNIX 1)
endif()

if(IS_WIN)
    add_custom_command(TARGET example_extension PRE_BUILD
                        COMMAND ${CMAKE_COMMAND} -E copy
                            ${CMAKE_SOURCE_DIR}/../../build/Release/jclj.lib ${CMAKE_SOURCE_DIR}/build)
    target_link_libraries(example_extension PRIVATE jclj)
else()
    target_link_options(example_extension PRIVATE
        "LINKER:-undefined,dynamic_lookup"
    )
endif()