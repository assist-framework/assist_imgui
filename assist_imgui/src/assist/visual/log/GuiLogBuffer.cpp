#include <assist/visual/log/GuiLogBuffer.h>

#include <iostream>
#include <streambuf>

namespace assist::visual {

GuiLogBuffer & GuiLogBuffer::instance()
{
    // Deliberately keep the buffer alive until process termination: writers may
    // still flush while static objects from other plugins are being destroyed.
    static auto * buffer = new GuiLogBuffer;
    return *buffer;
}

void GuiLogBuffer::append(const char * text, std::size_t size, Channel channel)
{
    if (!text || size == 0)
        return;

    std::lock_guard<std::mutex> lock(m_mutex);
    m_text.append(text, size);
    if (channel == Channel::Error)
        ++m_error_writes;
    if (m_text.size() > MaxBytes)
        m_text.erase(0, m_text.size() - MaxBytes);
}

std::string GuiLogBuffer::snapshot() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_text;
}

void GuiLogBuffer::clear()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    m_text.clear();
    m_error_writes = 0;
}

std::size_t GuiLogBuffer::size() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_text.size();
}

std::size_t GuiLogBuffer::errorWrites() const
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_error_writes;
}

namespace {

class TeeStreamBuffer final : public std::streambuf {
public:
    TeeStreamBuffer(std::streambuf * terminal, GuiLogBuffer::Channel channel)
        : m_terminal(terminal), m_channel(channel)
    {}

protected:
    std::streamsize xsputn(const char * data, std::streamsize size) override
    {
        if (size > 0)
            GuiLogBuffer::instance().append(data, static_cast<std::size_t>(size), m_channel);
        return m_terminal ? m_terminal->sputn(data, size) : size;
    }

    int_type overflow(int_type value) override
    {
        if (traits_type::eq_int_type(value, traits_type::eof()))
            return traits_type::not_eof(value);
        const char character = traits_type::to_char_type(value);
        GuiLogBuffer::instance().append(&character, 1, m_channel);
        return m_terminal ? m_terminal->sputc(character) : value;
    }

    int sync() override
    {
        return m_terminal ? m_terminal->pubsync() : 0;
    }

private:
    std::streambuf * m_terminal;
    GuiLogBuffer::Channel m_channel;
};

class StreamCapture final {
public:
    StreamCapture()
        : m_cout_original(std::cout.rdbuf())
        , m_cerr_original(std::cerr.rdbuf())
        , m_clog_original(std::clog.rdbuf())
        , m_cout(m_cout_original, GuiLogBuffer::Channel::Output)
        , m_cerr(m_cerr_original, GuiLogBuffer::Channel::Error)
        , m_clog(m_clog_original, GuiLogBuffer::Channel::Error)
    {
        std::cout.rdbuf(&m_cout);
        std::cerr.rdbuf(&m_cerr);
        std::clog.rdbuf(&m_clog);
    }

    ~StreamCapture()
    {
        std::cout.rdbuf(m_cout_original);
        std::cerr.rdbuf(m_cerr_original);
        std::clog.rdbuf(m_clog_original);
    }

private:
    std::streambuf * m_cout_original;
    std::streambuf * m_cerr_original;
    std::streambuf * m_clog_original;
    TeeStreamBuffer m_cout;
    TeeStreamBuffer m_cerr;
    TeeStreamBuffer m_clog;
};

// Installing the tee when assist_imgui is loaded captures scene/plugin errors
// that occur before the Main context page is first drawn.
StreamCapture streamCapture;

} // namespace
} // namespace assist::visual
