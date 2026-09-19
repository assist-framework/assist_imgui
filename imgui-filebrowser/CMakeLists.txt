cmake_minimum_required(VERSION 3.10)
project(imgui-filebrowser)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)
add_definitions(-w)

include_directories(imgui-filebrowser/)

list(APPEND HEADER_FILES
    imgui-filebrowser/imfilebrowser.h
)


find_package(imgui REQUIRED)

add_library(${PROJECT_NAME} INTERFACE ${HEADER_FILES})

target_link_libraries(${PROJECT_NAME} INTERFACE imgui)
