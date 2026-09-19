cmake_minimum_required(VERSION 3.10)
project(assist_imgui_ffmpeg)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)
include_directories(src/)

find_package(assist_imgui REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(ASSIST_FFMPEG REQUIRED IMPORTED_TARGET libavcodec libavformat libavutil libswscale)
find_package(OpenGL REQUIRED)

file(GLOB_RECURSE HEADER_FILES "src/*.h")
file(GLOB_RECURSE SOURCE_FILES "src/*.cpp")
add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} assist_imgui PkgConfig::ASSIST_FFMPEG OpenGL::GL)
assist_create_autoload(${PROJECT_NAME} assist_imgui)
