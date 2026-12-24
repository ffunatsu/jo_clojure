cmake_minimum_required (VERSION 3.12.0)
project (jo_clojure CXX)

# if(CMAKE_CXX_COMPILER_ID MATCHES "Clang" OR 
#    CMAKE_CXX_COMPILER_ID MATCHES "AppleClang" OR
#    CMAKE_CXX_COMPILER_ID MATCHES "GNU")
#     add_compile_options(-fno-rtti)
# endif()

set(CMAKE_CXX_STANDARD 23)

option(DEBUG "Enable debug log" OFF)
option(USE_DYLIB "Enable dylib feature" ON)
option(EXAMPLE_DYLIB "Build example dylib" ON)

add_executable(jclj "src/jo_clojure.cpp")

target_include_directories(jclj PRIVATE ext)
target_include_directories(jclj PRIVATE include)

set_target_properties(jclj PROPERTIES
    ENABLE_EXPORTS ON
)

if(DEBUG)
    target_compile_definitions(jclj PRIVATE -DDEBUG)
endif()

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

if (${CMAKE_SYSTEM_NAME} MATCHES "Darwin")
    set(IS_MAC 1)
else()
    set(IS_MAC 0)
endif()

if(EXAMPLE_DYLIB)
    add_library(example_lib SHARED "examples/example_lib.cpp")

    if(IS_WIN)
        add_custom_command(TARGET example_lib POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy
                            $<TARGET_FILE_DIR:example_lib>/example_lib.dll ${CMAKE_SOURCE_DIR}/examples/)
    elseif(IS_MAC)
        add_custom_command(TARGET example_lib POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy
                            $<TARGET_FILE_DIR:example_lib>/libexample_lib.dylib ${CMAKE_SOURCE_DIR}/examples/)
    elseif(IS_UNIX)
        add_custom_command(TARGET example_lib POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy
                            $<TARGET_FILE_DIR:example_lib>/libexample_lib.so ${CMAKE_SOURCE_DIR}/examples/)
    endif()
endif()

if(USE_DYLIB)

    # include(FetchContent)
    # FetchContent_Declare(
    #     dylib
    #     GIT_REPOSITORY "https://github.com/martin-olivier/dylib"
    #     GIT_TAG        "v3.0.1"
    # )
    # FetchContent_MakeAvailable(dylib)

    # add_subdirectory(ext/dylib)
    # target_link_libraries(jclj PRIVATE dylib)

    # find_package(infix REQUIRED)
    # target_link_libraries(jclj PRIVATE infix::infix)

    add_subdirectory(ext/infix)
    # target_include_directories(jclj PRIVATE ext/infix/include)
    target_link_libraries(jclj PRIVATE infix)

else()
    target_compile_definitions(jclj PRIVATE -DNO_DYLIB)
endif()

if(IS_UNIX)
    # CXXFLAGS=-std=c++17 -Iext -DNO_SOKOL -DNO_MYSQL -DNO_NFD

    target_compile_definitions(jclj PRIVATE -DNO_MYSQL -DNO_SOKOL -DNO_NFD)
    target_compile_options(jclj PRIVATE -O3 -fexceptions)
    target_link_libraries(jclj PRIVATE pthread)

    if(IS_MSYS)
    	target_link_libraries(jclj PRIVATE wsock32)
    	target_link_libraries(jclj PRIVATE ws2_32.lib)
    endif()

elseif(IS_WIN)
    # cl /O2 /Zi /Iext /DNO_MYSQL jo_clojure.cpp imgui/imgui.cpp imgui/imgui_widgets.cpp imgui/imgui_draw.cpp imgui/imgui_tables.cpp imgui/imgui_demo.cpp /EHsc- /D_CRT_SECURE_NO_WARNINGS OLE32.LIB 

    target_sources(jclj
        PRIVATE
            src/imgui/imgui.cpp
            src/imgui/imgui_widgets.cpp
            src/imgui/imgui_draw.cpp
            src/imgui/imgui_tables.cpp
            src/imgui/imgui_demo.cpp
    )

    target_compile_options(jclj PRIVATE /O2 /Zi /EHsc-)
    target_compile_definitions(jclj PRIVATE -DNO_MYSQL -D_CRT_SECURE_NO_WARNINGS)
    target_link_libraries(jclj PRIVATE OLE32.LIB)
else()
endif()