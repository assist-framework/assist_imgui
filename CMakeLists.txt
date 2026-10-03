add_subdirectory(imgui)
add_subdirectory(imgui-filebrowser)

add_assist_plugin(assist_imgui)
add_assist_plugin(assist_pylib_imgui)
add_assist_plugin(assist_ast_imgui)

# Keep the encoder dependency out of assist_imgui itself.
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(ASSIST_FFMPEG QUIET IMPORTED_TARGET libavcodec libavformat libavutil libswscale)
endif()
find_package(OpenGL QUIET)
if(PkgConfig_FOUND AND ASSIST_FFMPEG_FOUND AND OpenGL_FOUND)
    add_assist_plugin(assist_imgui_ffmpeg)
else()
    message(STATUS "assist_imgui_ffmpeg disabled: FFmpeg development libraries or OpenGL missing")
endif()
