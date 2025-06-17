#include <assist/visual/VisualFactory.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <iostream>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

VisualFactory *VisualFactory::getRoot()
{
    static VisualFactory *root = NULL;
    if (root == NULL)
        root = new VisualFactory();
    return root;
}

int node_tree = VisualFactory::add<core::BaseNode>([](core::BaseNode * node) {
    if (ImGui::TreeNodeEx(node->getName(),ImGuiTreeNodeFlags_DefaultOpen)) {
        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {

            draw_selection(*it);
        }

        ImGui::TreePop();
    }
});

}
