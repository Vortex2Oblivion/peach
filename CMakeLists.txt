cmake_minimum_required(VERSION 4.1)

project(peach LANGUAGES CXX VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 20)

file(GLOB_RECURSE PEACH_SRC ${CMAKE_CURRENT_SOURCE_DIR}/peach/*.cpp)


set(IMGUI_DIR external/imgui)
set(IMGUI_SRC
        ${IMGUI_DIR}/imgui.cpp
        ${IMGUI_DIR}/imgui_demo.cpp
        ${IMGUI_DIR}/imgui_draw.cpp
        ${IMGUI_DIR}/imgui_tables.cpp
        ${IMGUI_DIR}/imgui_widgets.cpp
)

set(RL_IMGUI_DIR external/rlimgui)
set(RL_IMGUI_SRC ${RL_IMGUI_DIR}/rlImGui.cpp)

set(MAC_SRC)
if(APPLE)
    set(MAC_SRC peach/system/OS.mm)
endif()

add_library(${PROJECT_NAME} STATIC ${PEACH_SRC} ${IMGUI_SRC} ${RL_IMGUI_SRC} ${MAC_SRC})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/ ${CMAKE_CURRENT_SOURCE_DIR}/${IMGUI_DIR} ${CMAKE_CURRENT_SOURCE_DIR}/${RL_IMGUI_DIR})

add_compile_definitions(SUPPORT_BUSY_WAIT_LOOP)
add_subdirectory(external/raylib)
target_link_libraries(${PROJECT_NAME} raylib)

add_subdirectory(external/pugixml)
target_link_libraries(${PROJECT_NAME} pugixml)

add_subdirectory(external/eventpp)
target_link_libraries(${PROJECT_NAME} eventpp)


if (WIN32)
    target_link_libraries(${PROJECT_NAME} dwmapi)
endif ()


if (LINUX)
    add_compile_definitions(PEACH_LINUX)
elseif (WIN32)
    add_compile_definitions(PEACH_WINDOWS)
elseif (ANDROID)
    add_compile_definitions(PEACH_ANDROID)
elseif (IOS)
    add_compile_definitions(PEACH_IOS)
elseif (APPLE)
    add_compile_definitions(PEACH_MACOS)
elseif (BSD)
    add_compile_definitions(PEACH_BSD)
endif ()
