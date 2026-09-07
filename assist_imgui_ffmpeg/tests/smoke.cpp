#define GL_GLEXT_PROTOTYPES
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GL/gl.h>
#include <GL/glext.h>
#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <assist/visual/window/VideoRecorder.h>
#include <assist/visual/ffmpeg/Mp4Encoder.h>
#include <filesystem>
#include <fstream>
#include <thread>
#include <chrono>
#include <iostream>
#include <stdexcept>

namespace assist::visual {
std::shared_ptr<VideoRecorder>& VideoRecorder::instance() {
    static std::shared_ptr<VideoRecorder> value;
    return value;
}
}
void require(bool ok, const char* text) { if (!ok) throw std::runtime_error(text); }
int main(int argc, char** argv) {
    require(argc == 2, "output folder required");
    std::filesystem::create_directories(argv[1]);
    std::filesystem::current_path(argv[1]);
    std::ofstream("scene.flow") << "test";
    auto& recorder = assist::visual::VideoRecorder::instance();
    require(bool(recorder), "plugin registration");
    int windowToken = 0, otherToken = 0;
    auto* window = reinterpret_cast<assist::visual::MainWindow*>(&windowToken);
    auto* other = reinterpret_cast<assist::visual::MainWindow*>(&otherToken);
    recorder->start(window, "", 30, 23);
    require(!recorder->recording(), "unsaved scene must be rejected");
    recorder->start(window, "missing.flow", 30, 23);
    require(!recorder->recording(), "missing scene must be rejected");
    recorder->start(nullptr, "scene.flow", 30, 23);
    require(!recorder->recording(), "missing window must be rejected");

    EGLDisplay display = eglGetPlatformDisplay(EGL_PLATFORM_SURFACELESS_MESA, EGL_DEFAULT_DISPLAY, nullptr);
    require(display != EGL_NO_DISPLAY, "EGL display");
    require(eglInitialize(display, nullptr, nullptr), "EGL initialize");
    require(eglBindAPI(EGL_OPENGL_API), "EGL OpenGL API");
    EGLint attributes[] = {EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_NONE};
    EGLConfig config;
    EGLint count;
    require(eglChooseConfig(display, attributes, &config, 1, &count) && count, "EGL configuration");
    EGLint size[] = {EGL_WIDTH,65,EGL_HEIGHT,49,EGL_NONE};
    EGLSurface surface = eglCreatePbufferSurface(display, config, size);
    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, nullptr);
    require(eglMakeCurrent(display, surface, surface, context), "EGL current context");
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::GetIO().DisplaySize = ImVec2(65,49);
    ImGui::GetIO().DeltaTime = 1.0f/30;
    require(ImGui_ImplOpenGL3_Init("#version 130"), "ImGui GL renderer");
    auto render = [&] {
        glBindFramebuffer(GL_FRAMEBUFFER,0);
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();
        auto* draw = ImGui::GetBackgroundDrawList();
        draw->AddRectFilled(ImVec2(0,0), ImVec2(65,24), IM_COL32(255,0,0,255));
        draw->AddRectFilled(ImVec2(0,24), ImVec2(65,49), IM_COL32(0,0,255,255));
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    };
    recorder->start(window, "scene.flow", 30, 23);
    require(recorder->records(window) && !recorder->records(other), "capture window ownership");
    recorder->capture(other);
    require(std::filesystem::file_size("scene_recording_1.mp4") == 0, "other window must not capture");
    GLuint pbo, fbo;
    glGenBuffers(1,&pbo);
    glGenFramebuffers(1,&fbo);
    for (int i=0; i<8; ++i) {
        render();
        glBindFramebuffer(GL_READ_FRAMEBUFFER,fbo);
        glBindBuffer(GL_PIXEL_PACK_BUFFER,pbo);
        glPixelStorei(GL_PACK_ALIGNMENT,8);
        glPixelStorei(GL_PACK_ROW_LENGTH,128);
        glPixelStorei(GL_PACK_SKIP_ROWS,3);
        glPixelStorei(GL_PACK_SKIP_PIXELS,5);
        recorder->capture(window);
        require(recorder->recording(), recorder->status().c_str());
        GLint state;
        glGetIntegerv(GL_READ_FRAMEBUFFER_BINDING,&state); require(state==int(fbo), "restore framebuffer");
        glGetIntegerv(GL_PIXEL_PACK_BUFFER_BINDING,&state); require(state==int(pbo), "restore PBO");
        glGetIntegerv(GL_PACK_ALIGNMENT,&state); require(state==8, "restore alignment");
        glGetIntegerv(GL_PACK_ROW_LENGTH,&state); require(state==128, "restore row length");
        glGetIntegerv(GL_PACK_SKIP_ROWS,&state); require(state==3, "restore row skip");
        glGetIntegerv(GL_PACK_SKIP_PIXELS,&state); require(state==5, "restore pixel skip");
        require(glGetError()==GL_NO_ERROR, "GL error after capture");
        std::this_thread::sleep_for(std::chrono::milliseconds(40));
    }
    recorder->stop();
    require(!recorder->recording() && recorder->status().find("Saved:")==0, "finalization");
    auto originalSize = std::filesystem::file_size("scene_recording_1.mp4");
    recorder->start(window,"scene.flow",30,23);
    render();
    recorder->capture(window);
    ImGui::GetIO().DisplaySize = ImVec2(64,48);
    render();
    recorder->capture(window);
    require(!recorder->recording() && recorder->status().find("resized")!=std::string::npos, "resize finalization");
    require(std::filesystem::file_size("scene_recording_1.mp4")==originalSize, "do not overwrite");
    recorder->start(window,"scene.flow",30,23);
    recorder->stop();
    require(!std::filesystem::exists("scene_recording_3.mp4"), "cancel empty recording");
    recorder->start(window,"scene.flow",0,23);
    render();
    recorder->capture(window);
    require(!recorder->recording() && recorder->status().find("error")!=std::string::npos, "encoder failure handling");
    require(!std::filesystem::exists("scene_recording_3.mp4"), "clean failed recording");
    glBindBuffer(GL_PIXEL_PACK_BUFFER,0);
    glBindFramebuffer(GL_FRAMEBUFFER,0);
    glDeleteBuffers(1,&pbo);
    glDeleteFramebuffers(1,&fbo);
    ImGui_ImplOpenGL3_Shutdown();
    ImGui::DestroyContext();
    eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
    eglDestroyContext(display,context);
    eglDestroySurface(display,surface);
    eglTerminate(display);
    std::cout << "PASS: plugin registration, capture, GL state, odd dimensions, stop/restart, unique paths, resize, errors\n";
}
