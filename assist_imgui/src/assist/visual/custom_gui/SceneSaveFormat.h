#pragma once

#include <algorithm>
#include <filesystem>
#include <string>
#include <vector>

namespace assist::visual {

// imgui-filebrowser inserts a synthetic "all supported types" filter at
// index 0 if multiple filters are provided and none is the wildcard ".*".
inline bool sceneSaveHasCombinedFilter(const std::vector<std::string>& extensions)
{
    return extensions.size() > 1 &&
           std::find(extensions.begin(), extensions.end(), ".*") == extensions.end();
}

inline unsigned int sceneSaveFilterIndex(const std::vector<std::string>& extensions,
                                        const std::string& extension)
{
    const auto it = std::find(extensions.begin(), extensions.end(), extension);
    if (it == extensions.end())
        return 0;
    return static_cast<unsigned int>(std::distance(extensions.begin(), it)) +
           (sceneSaveHasCombinedFilter(extensions) ? 1u : 0u);
}

inline std::string sceneSaveFilterExtension(const std::vector<std::string>& extensions,
                                            unsigned int filterIndex)
{
    if (sceneSaveHasCombinedFilter(extensions)) {
        if (filterIndex == 0)
            return {}; // "all supported types" is not a format choice.
        --filterIndex;
    }
    return filterIndex < extensions.size() ? extensions[filterIndex] : std::string{};
}

// The last user action wins: explicitly typing a supported suffix selects
// that format, while changing the file browser's filter afterwards replaces
// the suffix. Without a suffix, the chosen/default filter supplies one.
inline std::filesystem::path sceneSaveAsTarget(
    std::filesystem::path filename,
    const std::vector<std::string>& extensions,
    const std::string& selectedExtension,
    bool filterChangedAfterFilename)
{
    if (filename.empty())
        return filename;

    const auto typed = filename.extension().string();
    const bool validTyped = std::find(extensions.begin(), extensions.end(), typed) != extensions.end();

    if (validTyped && !filterChangedAfterFilename)
        return filename;

    if (!selectedExtension.empty() && selectedExtension != ".*") {
        filename.replace_extension(selectedExtension);
    }
    return filename;
}

} // namespace assist::visual
