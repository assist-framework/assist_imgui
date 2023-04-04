#cmake_minimum_required(VERSION 3.5)
set(PROJECT imgui)

git_clone(
        PROJECT_NAME    ${PROJECT}
        GIT_URL         https://github.com/ocornut/imgui.git
        GIT_BRANCH      master)
 
include_directories(imgui/)
include_directories(imgui/backends/)

list(APPEND IMGUI_HEADER_FILES
    imgui/imgui_internal.h
    imgui/imstb_truetype.h
    imgui/imgui.h
    imgui/imconfig.h
    imgui/imstb_rectpack.h
    imgui/imstb_textedit.h
    #imgui/backends/imgui_impl_dx11.h
    #imgui/backends/imgui_impl_glut.h
    imgui/backends/imgui_impl_glfw.h
    #imgui/backends/imgui_impl_sdlrenderer.h
    #imgui/backends/imgui_impl_dx9.h
    #imgui/backends/imgui_impl_dx10.h
    #imgui/backends/imgui_impl_sdl.h
    #imgui/backends/imgui_impl_allegro5.h
    #imgui/backends/imgui_impl_vulkan.h
    #imgui/backends/imgui_impl_wgpu.h
    #imgui/backends/imgui_impl_opengl3_loader.h
    #imgui/backends/imgui_impl_osx.h
    #imgui/backends/imgui_impl_win32.h
    #imgui/backends/imgui_impl_android.h
    #imgui/backends/imgui_impl_dx12.h
    #imgui/backends/imgui_impl_opengl2.h
    imgui/backends/imgui_impl_opengl3.h
    #imgui/backends/imgui_impl_metal.h
    imgui/misc/cpp/imgui_stdlib.h
    imgui/misc/single_file/imgui_single_file.h
    imgui/misc/freetype/imgui_freetype.h
    imgui/examples/libs/usynergy/uSynergy.h
    imgui/examples/libs/glfw/include/GLFW/glfw3native.h
    imgui/examples/libs/glfw/include/GLFW/glfw3.h
    imgui/examples/example_allegro5/imconfig_allegro5.h
)


list(APPEND IMGUI_SOURCE_FILES
    imgui/imgui_tables.cpp
    imgui/imgui_widgets.cpp
    imgui/imgui_demo.cpp
    #imgui/backends/imgui_impl_dx11.cpp
    #imgui/backends/imgui_impl_glut.cpp
    #imgui/backends/imgui_impl_opengl2.cpp
    imgui/backends/imgui_impl_opengl3.cpp
    #imgui/backends/imgui_impl_win32.cpp
    #imgui/backends/imgui_impl_dx10.cpp
    #imgui/backends/imgui_impl_dx9.cpp
    imgui/backends/imgui_impl_glfw.cpp
    #imgui/backends/imgui_impl_vulkan.cpp
    #imgui/backends/imgui_impl_android.cpp
    #imgui/backends/imgui_impl_wgpu.cpp
    #imgui/backends/imgui_impl_sdlrenderer.cpp
    #imgui/backends/imgui_impl_dx12.cpp
    #imgui/backends/imgui_impl_allegro5.cpp
    #imgui/backends/imgui_impl_sdl.cpp
    imgui/imgui_draw.cpp
    imgui/misc/cpp/imgui_stdlib.cpp
    imgui/misc/fonts/binary_to_compressed_c.cpp
    imgui/misc/freetype/imgui_freetype.cpp
    imgui/imgui.cpp
    #imgui/examples/example_glut_opengl2/main.cpp
    #imgui/examples/example_glfw_opengl2/main.cpp
    #imgui/examples/example_win32_directx10/main.cpp
    #imgui/examples/example_sdl_sdlrenderer/main.cpp
    #imgui/examples/example_sdl_vulkan/main.cpp
    #imgui/examples/example_sdl_directx11/main.cpp
    #imgui/examples/example_win32_directx11/main.cpp
    #imgui/examples/example_win32_directx9/main.cpp
    #imgui/examples/example_allegro5/main.cpp
    #imgui/examples/example_android_opengl3/main.cpp
    #imgui/examples/example_emscripten_opengl3/main.cpp
    #imgui/examples/example_emscripten_wgpu/main.cpp
    #imgui/examples/example_null/main.cpp
    ##imgui/examples/example_sdl_opengl3/main.cpp
    #imgui/examples/example_glfw_opengl3/main.cpp
    #imgui/examples/example_sdl_opengl2/main.cpp
    #imgui/examples/example_win32_directx12/main.cpp
    #imgui/examples/example_glfw_vulkan/main.cpp
)


find_package(Freetype REQUIRED)
include_directories(${FREETYPE_INCLUDE_DIRS})

add_library(${PROJECT} SHARED ${IMGUI_SOURCE_FILES} ${IMGUI_HEADER_FILES})

target_link_libraries(${PROJECT} freetype)
        
get_target_property(TARGET_INCLUDE ${PROJECT} INCLUDE_DIRECTORIES)
target_include_directories(${PROJECT} PUBLIC
    "$<BUILD_INTERFACE:${TARGET_INCLUDE}>"
    "$<INSTALL_INTERFACE:src>"
)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/imguiconfig.cmake.in
                ${CMAKE_BINARY_DIR}/cmake/${PROJECT}Config.cmake @ONLY)

file(APPEND ${CMAKE_BINARY_DIR}/cmake/${PROJECT}Config.cmake
    "if(NOT TARGET ${PROJECT})
        include(\${CMAKE_CURRENT_LIST_DIR}/${PROJECT}Targets.cmake)
    endif()"
)

set_target_properties(${PROJECT} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/install/plugins)

install(
    TARGETS ${PROJECT}
    EXPORT ${PROJECT}
)

export(
    EXPORT ${PROJECT}
    FILE "${CMAKE_BINARY_DIR}/cmake/${PROJECT}Targets.cmake"
)

#add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
#target_link_libraries(${PROJECT_NAME} dl)

#create_package()

