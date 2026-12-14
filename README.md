# Assist ImGui

Assist ImGui supplies the interactive interface layer shared by ASSIST desktop applications. Plugins can contribute inspectors and controls without creating their own window or event loop.

## Modules

- **`assist_imgui`** contains the common inspectors, menus and widget contracts.
- **`assist_ast_imgui`** persists ImGui-related application structure.
- **`assist_pylib_imgui`** exposes interface construction to Python.
- **`assist_imgui_ffmpeg`** adds controls for FFmpeg-backed media workflows.

Assist GLFW provides the underlying application window; this package focuses on interaction.

## Split views

The two icons next to the screenshot controls split the active pane **left/right**
or **top/bottom**. Hovering previews the split; clicking inside a pane makes it
active (outlined). Each pane can be split again, and separators can be dragged.
The new pane reuses the most recently viewed GUI not already on screen, or offers
a GUI picker. A GUI instance is never rendered in two panes simultaneously.

In split mode, **View → View N — GUI name** selects the GUI for each pane and
provides **Remove this view**, which frees its space without closing the GUI.
Selecting a GUI already shown in another pane swaps their assignments.
**View → Single view** returns to the normal tabs (hidden for a single GUI).
Split panes never show tabs. Layouts are saved with the scene's window settings;
older column-only layouts are still supported.

Regression tests live in `assist_imgui/tests/`: `test_view_split_layout.cpp` tests
the layout model without a GUI, and `test_recursive_views.cpp` exercises ImGui
frames and mouse events against the built Assist libraries without opening a
native window or loading a scene.

## Widget Inspector

Each Widget Inspector displays one scene widget, selected through its searchable
dropdown. The selection is stored in its `source` parameter with the GUI settings.
To monitor several widgets, open several Widget Inspectors and assign them to
Assist split views using **View → View N**. There are no internal inspector splits.
`test_widget_inspector.cpp` checks selection changes and independent inspectors in
the outer Assist layout.
