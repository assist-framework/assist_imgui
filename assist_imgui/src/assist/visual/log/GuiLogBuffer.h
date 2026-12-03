#pragma once

#include <cstddef>
#include <mutex>
#include <string>

namespace assist::visual {

/**
 * Bounded copy of the process C++ streams used by the Main context page.
 *
 * The stream capture is a tee: output continues to be written to the terminal.
 * Keeping this service in assist_imgui avoids coupling the simulation core to
 * any graphical diagnostics facility.
 */
class GuiLogBuffer {
public:
    enum class Channel { Output, Error };

    static GuiLogBuffer & instance();

    void append(const char * text, std::size_t size, Channel channel);
    std::string snapshot() const;
    void clear();
    std::size_t size() const;
    std::size_t errorWrites() const;

private:
    static constexpr std::size_t MaxBytes = 1024u * 1024u;

    mutable std::mutex m_mutex;
    std::string m_text;
    std::size_t m_error_writes = 0;
};

} // namespace assist::visual
