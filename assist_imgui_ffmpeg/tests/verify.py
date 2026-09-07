import json
import subprocess
import sys
from pathlib import Path

folder = Path(sys.argv[1])
for name, frames in [("scene_recording_1.mp4", 8), ("scene_recording_2.mp4", 1)]:
    path = folder / name
    probe = json.loads(subprocess.check_output([
        "ffprobe", "-v", "error", "-select_streams", "v:0", "-show_streams",
        "-show_frames", "-of", "json", str(path)]))
    stream = probe["streams"][0]
    assert stream["codec_name"] == "h264"
    assert (stream["width"], stream["height"]) == (66, 50)
    assert len(probe["frames"]) == frames
    pts = [float(f["best_effort_timestamp_time"]) for f in probe["frames"]]
    assert all(b > a for a, b in zip(pts, pts[1:]))
    if frames == 8:
        assert pts[-1] >= 0.26, "Slow rendering must preserve wall-clock timing"
    raw = subprocess.check_output([
        "ffmpeg", "-v", "error", "-i", str(path), "-frames:v", "1",
        "-f", "rawvideo", "-pix_fmt", "rgb24", "-"])
    def pixel(x, y):
        return tuple(raw[(y * 66 + x) * 3:(y * 66 + x) * 3 + 3])
    top, bottom = pixel(32, 8), pixel(32, 40)
    assert top[0] > 220 and top[1] < 30 and top[2] < 30, top
    assert bottom[2] > 220 and bottom[0] < 30 and bottom[1] < 30, bottom
    print(f"PASS {name}: H.264, 66x50, {frames} frames, correct colors and orientation")
