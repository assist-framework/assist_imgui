#include "Mp4Encoder.h"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/opt.h>
#include <libswscale/swscale.h>
}
#include <stdexcept>

namespace assist::visual::ffmpeg {
namespace {
void check(int code, const char* operation) {
    if (code >= 0) return;
    char error[AV_ERROR_MAX_STRING_SIZE];
    av_strerror(code, error, sizeof(error));
    throw std::runtime_error(std::string(operation) + ": " + error);
}
}

Mp4Encoder::~Mp4Encoder() {
    try { finish(); } catch (...) { release(); }
}

void Mp4Encoder::open(const std::string& path, int width, int height, int fps, int quality) {
    if (m_format) throw std::runtime_error("Encoder already open");
    if (width < 2 || height < 2 || width > 16384 || height > 16384 || fps < 1 || fps > 120 || quality < 0 || quality > 51)
        throw std::runtime_error("Invalid recording dimensions, frame rate or quality");
    try {
        const AVCodec* encoder = avcodec_find_encoder_by_name("libx264");
        if (!encoder) throw std::runtime_error("FFmpeg was built without the libx264 H.264 encoder");
        check(avformat_alloc_output_context2(&m_format, nullptr, "mp4", path.c_str()), "Create MP4");
        if (!m_format) throw std::bad_alloc();
        m_codec = avcodec_alloc_context3(encoder);
        m_frame = av_frame_alloc();
        m_packet = av_packet_alloc();
        m_stream = avformat_new_stream(m_format, nullptr);
        if (!m_codec || !m_frame || !m_packet || !m_stream) throw std::bad_alloc();
        m_width = width;
        m_height = height;
        // YUV420 requires even dimensions; scale by at most one pixel.
        m_codec->width = width + (width % 2);
        m_codec->height = height + (height % 2);
        m_codec->pix_fmt = AV_PIX_FMT_YUV420P;
        m_codec->time_base = AVRational{1, fps};
        m_codec->framerate = AVRational{fps, 1};
        m_codec->gop_size = fps * 2;
        m_codec->max_b_frames = 0;
        m_codec->thread_count = 2;
        if (m_format->oformat->flags & AVFMT_GLOBALHEADER) m_codec->flags |= AV_CODEC_FLAG_GLOBAL_HEADER;
        check(av_opt_set(m_codec->priv_data, "preset", "ultrafast", 0), "Set H.264 preset");
        check(av_opt_set(m_codec->priv_data, "tune", "zerolatency", 0), "Set H.264 latency");
        check(av_opt_set_int(m_codec->priv_data, "crf", quality, 0), "Set H.264 quality");
        check(avcodec_open2(m_codec, encoder, nullptr), "Open H.264 encoder");
        m_stream->time_base = m_codec->time_base;
        m_stream->avg_frame_rate = m_codec->framerate;
        check(avcodec_parameters_from_context(m_stream->codecpar, m_codec), "Set stream parameters");
        m_frame->format = m_codec->pix_fmt;
        m_frame->width = m_codec->width;
        m_frame->height = m_codec->height;
        check(av_frame_get_buffer(m_frame, 32), "Allocate video frame");
        m_scale = sws_getContext(width, height, AV_PIX_FMT_RGBA, m_codec->width, m_codec->height,
            AV_PIX_FMT_YUV420P, SWS_BILINEAR, nullptr, nullptr, nullptr);
        if (!m_scale) throw std::runtime_error("Cannot create RGBA to YUV converter");
        check(avio_open(&m_format->pb, path.c_str(), AVIO_FLAG_WRITE), "Open video file");
        check(avformat_write_header(m_format, nullptr), "Write MP4 header");
        m_header = true;
        m_lastPts = -1;
    } catch (...) {
        release();
        throw;
    }
}

void Mp4Encoder::send(AVFrame* frame) {
    check(avcodec_send_frame(m_codec, frame), "Send video frame");
    for (;;) {
        int result = avcodec_receive_packet(m_codec, m_packet);
        if (result == AVERROR(EAGAIN) || result == AVERROR_EOF) break;
        check(result, "Encode video");
        if (m_packet->duration <= 0) m_packet->duration = 1;
        av_packet_rescale_ts(m_packet, m_codec->time_base, m_stream->time_base);
        m_packet->stream_index = m_stream->index;
        result = av_interleaved_write_frame(m_format, m_packet);
        av_packet_unref(m_packet);
        check(result, "Write video packet");
    }
}

void Mp4Encoder::write(const uint8_t* rgba, int64_t pts) {
    if (!m_header || !rgba || pts < 0 || pts <= m_lastPts) throw std::runtime_error("Invalid video frame or timestamp");
    check(av_frame_make_writable(m_frame), "Prepare video frame");
    const uint8_t* source[] = {rgba + size_t(m_height - 1) * size_t(m_width) * 4, nullptr, nullptr, nullptr};
    const int stride[] = {-m_width * 4, 0, 0, 0};
    if (sws_scale(m_scale, source, stride, 0, m_height, m_frame->data, m_frame->linesize) != m_codec->height)
        throw std::runtime_error("Incomplete video frame conversion");
    m_frame->pts = pts;
    send(m_frame);
    m_lastPts = pts;
}

void Mp4Encoder::finish() {
    if (!m_header) { release(); return; }
    try {
        send(nullptr);
        check(av_write_trailer(m_format), "Finalize MP4");
        check(avio_closep(&m_format->pb), "Close MP4");
    } catch (...) {
        release();
        throw;
    }
    release();
}

void Mp4Encoder::release() noexcept {
    sws_freeContext(m_scale);
    m_scale = nullptr;
    av_packet_free(&m_packet);
    av_frame_free(&m_frame);
    avcodec_free_context(&m_codec);
    if (m_format) {
        if (m_format->pb) avio_closep(&m_format->pb);
        avformat_free_context(m_format);
    }
    m_format = nullptr;
    m_stream = nullptr;
    m_header = false;
}
}
