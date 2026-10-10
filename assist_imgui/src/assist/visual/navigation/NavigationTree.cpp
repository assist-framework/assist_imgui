#include <assist/visual/navigation/NavigationTree.h>

#include <algorithm>
#include <cctype>

namespace assist::visual {

bool hierarchy_matches(const ImGuiHierarchyNode& item,
                       const std::string& lowercase_filter) {
    if (lowercase_filter.empty()) return true;

    auto contains = [&lowercase_filter](std::string text) {
        std::transform(text.begin(), text.end(), text.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return text.find(lowercase_filter) != std::string::npos;
    };
    if (contains(item.hierarchyName()) || contains(item.hierarchyType())) return true;
    for (auto* child : item.hierarchyChildren())
        if (child && hierarchy_matches(*child, lowercase_filter)) return true;
    return false;
}

} // namespace assist::visual
