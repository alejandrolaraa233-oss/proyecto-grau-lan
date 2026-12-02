cmake_minimum_required(VERSION 3.22)
project(grau_lan LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

add_library(grau_lan SHARED
    grau_lan.cpp
    udp_client.cpp
    hook_gles.cpp
    render_cube.cpp
    imgui_menu.cpp
)

target_include_directories(grau_lan PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

find_library(GLESv2_LIB GLESv2)
find_library(android-lib android)
find_library(log-lib log)
find_library(dl-lib dl)

include(FetchContent)

// Hooking sin dependencia externa: `hook_gles.cpp` interpone `glDrawElements`
// y resuelve la original con dlopen/dlsym. No root, no ptrace, no Dobby.

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.9
)
FetchContent_GetProperties(imgui)
if(NOT imgui_POPULATED)
    FetchContent_Populate(imgui)
endif()

add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
)
target_include_directories(imgui PUBLIC ${imgui_SOURCE_DIR})

target_link_libraries(grau_lan PRIVATE
    ${GLESv2_LIB}
    ${android-lib}
    ${log-lib}
    ${dl-lib}
    imgui
)
