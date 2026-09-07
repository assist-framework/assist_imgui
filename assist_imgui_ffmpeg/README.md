# assist_imgui_ffmpeg

Optional Linux/OpenGL plugin recording the entire ImGui client window (menus,
widgets and rendered scene), without desktop decorations, other windows or audio.
No GLFW change is needed. The base ImGui plugin has no FFmpeg link dependency;
the button appears only when the recording plugin is loaded.

## Dependencies and build

On Debian/Ubuntu:

```sh
sudo apt-get install pkg-config libavcodec-dev libavformat-dev libavutil-dev libswscale-dev libgl-dev
```

FFmpeg must provide its `libx264` encoder (as in Ubuntu's FFmpeg packages).
The parent CMake detects the development libraries with pkg-config and registers
`assist_imgui_ffmpeg` via `add_assist_plugin` only when they and OpenGL are found.
Use the existing project's plugin option to enable it if new plugins default to off.
`assist_create_autoload(assist_imgui_ffmpeg assist_imgui)` loads it with ImGui.

## Usage

- Load/save a scene, then click the red circle next to **X** to start recording.
- The circle becomes a square; click again to finalize the MP4.
- Right-click the button to set the frame rate (1–120, default 30) and H.264 CRF
  (0–51, default 23; lower gives better quality and larger files).
- Settings belong to `MenuBar`, persist for the current process, and are locked
  during recording. Hover the button or open its context menu to see the output
  path or any error.
- Output: `<scene-stem>_recording_1.mp4`, then `_2`, etc., beside the scene.
  Existing videos are never overwritten. Unsaved/missing scenes are rejected.
- Only the window in which recording started is captured. Resizing that window
  stops and finalizes the recording; **X** and window destruction also finalize it.

Capture takes place after `ImGui_ImplOpenGL3_RenderDrawData` and before the backend
swaps buffers. Physical framebuffer dimensions are used for HiDPI; odd sizes are
scaled to the next even size for YUV420. OpenGL pixel-read state is restored.
RGBA is vertically flipped during conversion to YUV420. Encoding is synchronous,
with the ultrafast x264 preset and two encoding threads; high resolutions can
reduce GUI performance. The requested FPS caps capture frequency. Timestamps
follow wall time, so slower rendering holds frames instead of speeding up playback.
Normal shutdown flushes the encoder and MP4 trailer; forced termination cannot
guarantee a finalized file.

## Verification

After building `assist_imgui_ffmpeg`, run:

```sh
bash tests/run-smoke.sh /path/to/Assist-dev/build/Clang-RelWithDebInfo/install/lib
```

This separate test needs EGL/Mesa, Python 3 and the `ffmpeg`/`ffprobe` programs.
It renders ImGui in an offscreen OpenGL context and checks recording, pixel-pack
state restoration, window selection, start/stop, resize, filename collisions,
invalid inputs, and decoded H.264 frame count, orientation, colors and dimensions.
It does not start Assist or modify any real scene.
