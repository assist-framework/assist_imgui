#!/usr/bin/env bash
set -euo pipefail
# Argument: existing Assist build's install/lib directory containing libimgui.so.
lib_dir=$(realpath "${1:?Usage: bash run-smoke.sh /path/to/build/install/lib}")
test_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
plugin_dir=$(dirname -- "$test_dir")
imgui_dir=$(dirname -- "$plugin_dir")
scratch=$(mktemp -d "${TMPDIR:-/tmp}/assist-video-test.XXXXXX")
trap 'rm -rf -- "$scratch"' EXIT
read -r -a ffmpeg_flags <<< "$(pkg-config --cflags --libs libavcodec libavformat libswscale libavutil egl gl)"
"${CXX:-c++}" -std=c++17 -Wall -Wextra -Wpedantic \
    "$test_dir/smoke.cpp" "$plugin_dir/src/assist/visual/ffmpeg/Mp4Encoder.cpp" \
    "$plugin_dir/src/assist/visual/ffmpeg/Recorder.cpp" \
    -I"$imgui_dir/assist_imgui/src" -I"$plugin_dir/src" \
    -I"$imgui_dir/imgui/imgui" -I"$imgui_dir/imgui/imgui/backends" \
    -L"$lib_dir" -Wl,-rpath,"$lib_dir" -limgui "${ffmpeg_flags[@]}" -o "$scratch/smoke"
if ! "$scratch/smoke" "$scratch/output" > "$scratch/test.log" 2>&1; then
    cat "$scratch/test.log"
    exit 1
fi
tail -n 1 "$scratch/test.log"
python3 "$test_dir/verify.py" "$scratch/output"
