#pragma once

#include <cstdint>
#include <string>

struct AVFormatContext;
struct AVCodecContext;
struct AVFrame;
struct AVPacket;
struct AVStream;
struct SwsContext;

namespace assist::visual::ffmpeg {
// No OpenGL/ImGui dependency: accepts bottom-up RGBA pixels from glReadPixels.
class Mp4Encoder {
public:
    Mp4Encoder() = default;
    ~Mp4Encoder();
    Mp4Encoder(const Mp4Encoder&) = delete;
    Mp4Encoder& operator=(const Mp4Encoder&) = delete;
    void open(const std::string& path, int width, int height, int fps, int quality);
    void write(const uint8_t* rgba, int64_t pts);
    void finish();
    bool opened() const { return m_header; }
private:
    void release() noexcept;
    void send(AVFrame* frame);
    AVFormatContext* m_format = nullptr;
    AVCodecContext* m_codec = nullptr;
    AVFrame* m_frame = nullptr;
    AVPacket* m_packet = nullptr;
    AVStream* m_stream = nullptr;
    SwsContext* m_scale = nullptr;
    bool m_header = false;
    int m_width = 0, m_height = 0;
    int64_t m_lastPts = -1;
};
}
