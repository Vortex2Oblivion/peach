cmake_minimum_required(VERSION 4.1)

project(peach LANGUAGES CXX VERSION 0.0.1)

set(CMAKE_CXX_STANDARD 20)

file(GLOB_RECURSE PEACH_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)

set(MAC_SRC)
if(APPLE)
    set(MAC_SRC ${CMAKE_CURRENT_SOURCE_DIR}/src/utilities/MacOS.mm)
endif()

add_library(${PROJECT_NAME} STATIC ${PEACH_SRC} ${MAC_SRC})

target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_compile_definitions(SUPPORT_BUSY_WAIT_LOOP)
add_subdirectory(external/raylib)
target_link_libraries(${PROJECT_NAME} raylib)

add_subdirectory(external/pugixml)
target_link_libraries(${PROJECT_NAME} pugixml)