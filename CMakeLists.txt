cmake_minimum_required(VERSION 3.5)
project(assist_imgui)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_FLAGS -Wl,--no-as-needed)

add_compile_options(-Wall -Wextra -Wpedantic)
#add_compile_definitions(IMGUI_DEFINE_MATH_OPERATORS )

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
    "src/*.h"
    "src/*.inl"
)

file(GLOB_RECURSE SOURCE_FILES
    "src/*.cpp"
)

find_package(imgui REQUIRED)
find_package(imgui-filebrowser REQUIRED)
find_package(assist_core REQUIRED)
find_package(assist_glfw REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})

target_link_libraries(${PROJECT_NAME}
        assist_core
        assist_glfw
        freetype
        imgui
        imgui-filebrowser
        )

create_package()
