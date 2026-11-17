# Assist ImGui

Assist ImGui supplies the immediate-mode interface layer used by ASSIST graphical applications. It includes inspectors, menus, widgets and adapters that allow plugins to expose interactive controls without owning an application window.

The core module is complemented by AST, Python and optional FFmpeg integrations. Plugin-specific widgets can be combined in the same workspace because they share the ASSIST data model and scheduler.

Use Assist ImGui for interactive scientific tooling; use Assist GLFW for the underlying window and event loop.

## License

ASSIST-owned integration code is distributed under the MIT License. Dear ImGui and optional third-party dependencies retain their own licences.
