# Assist ImGui

Assist ImGui supplies the interactive interface layer shared by ASSIST desktop applications. Plugins can contribute inspectors and controls without creating their own window or event loop.

## Modules

- **`assist_imgui`** contains the common inspectors, menus and widget contracts.
- **`assist_ast_imgui`** persists ImGui-related application structure.
- **`assist_pylib_imgui`** exposes interface construction to Python.
- **`assist_imgui_ffmpeg`** adds controls for FFmpeg-backed media workflows.

Assist GLFW provides the underlying application window; this package focuses on interaction.
