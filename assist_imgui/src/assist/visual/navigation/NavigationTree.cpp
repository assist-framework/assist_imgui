#include <assist/visual/navigation/NavigationTree.h>

#include <assist/core/model/Context.h>
#include <algorithm>
#include <vector>
#include <cctype>

namespace assist::visual {

namespace {
std::vector<const ImGuiHierarchyChildrenProvider*>& childrenProviders() {
    static std::vector<const ImGuiHierarchyChildrenProvider*> providers;
    return providers;
}
}

int register_hierarchy_children_provider(const ImGuiHierarchyChildrenProvider* provider) {
    if (!provider) return 0;
    auto& providers = childrenProviders();
    if (std::find(providers.begin(), providers.end(), provider) == providers.end())
        providers.push_back(provider);
    return static_cast<int>(providers.size());
}

bool hierarchy_model_children(core::InternalDataOwner* owner,
                              std::vector<core::InternalDataOwner*>& result) {
    if (!owner) return false;
    for (const auto* provider : childrenProviders()) {
        if (provider->childrenFor(owner, result)) return true;
    }
    if (auto* context = dynamic_cast<core::ContainerContext*>(owner)) {
        for (auto* child : context->getNodes())
            if (child) result.push_back(child);
        return true;
    }
    return false;
}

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
