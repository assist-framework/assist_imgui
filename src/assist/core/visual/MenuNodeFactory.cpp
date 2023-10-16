#include <assist/core/visual/MenuNodeFactory.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {


//if (ImGui::TreeNode(node->getName().c_str())) {
//    if (core::BaseDataContainer::SPtr dn = std::dynamic_pointer_cast<core::BaseDataContainer>(node)) {
//        if (MenuSelect("Value",dn.get(),m_widget_draw)) {
//            m_widget_node = node;
//            auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitValueDrawer(dn));
//            m_widget_draw = widget_draw;

//            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//            {
//                TemporaryPopUpContainer * popup = node->internalData().get_or_create<visual::TemporaryPopUpContainer>();

//                popup->addPopup([widget_draw]() {
//                    ImVec2 size = ImGui::GetContentRegionAvail();
//                    widget_draw->draw(size.x,size.y);
//                    return true;
//                },("Data node " + dn->getName() + " value" ).c_str());
//            }
//        }
//    }

//    if (ImGui::TreeNode("Params")) {
//        for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
//            auto params = *it;

//            if (MenuSelect(params->getName().c_str(),params.get(),m_widget_draw)) {
//                m_widget_node = node;
//                auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitParamsDrawer(params));
//                m_widget_draw = widget_draw;

//                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                {
//                    TemporaryPopUpContainer * popup = node->internalData().get_or_create<visual::TemporaryPopUpContainer>();

//                    popup->addPopup([widget_draw]() {
//                        ImVec2 size = ImGui::GetContentRegionAvail();
//                        widget_draw->draw(size.x,size.y);
//                        return true;
//                    },(node->getName() + " param : " + params->getName()).c_str());
//                }
//            }
//        }
//        ImGui::TreePop();
//    }

//    if (core::TaskNode::SPtr tn = std::dynamic_pointer_cast<core::TaskNode>(node))
//    {
//        const std::set<core::BaseDataLinkContainer::SPtr> & outData = tn->getOutputData();
//        if(outData.size())
//        {
//            if (ImGui::TreeNode("DataOut")) {
//                for (core::BaseDataLinkContainer::SPtr dataOut : outData)
//                {
//                    if (MenuSelect(dataOut->getName().c_str(),dataOut.get(),m_widget_draw))
//                    {
//                        m_widget_node = node;
//                        auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitDataOutDrawer(dataOut));
//                        m_widget_draw = widget_draw;

//                        std::cout<<"Drawing dataout : "<<dataOut->getName()<<std::endl;

//                        if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                        {
//                            std::cout<<"Dataout is double clicked !"<<std::endl;

//                            tn->internalData().get_or_create<visual::TemporaryPopUpContainer>()->addPopup([widget_draw]()
//                                                                                                  {
//                                                                                                      ImVec2 size = ImGui::GetContentRegionAvail();
//                                                                                                      widget_draw->draw(size.x,size.y);
//                                                                                                      return true;

//                                                                                                  },(tn->getName() + " data out : " + dataOut->getName()).c_str());
//                        }
//                    }
//                }
//                ImGui::TreePop();
//            }
//        }

//        if (MenuSelect("Internal Task", tn.get(),m_widget_draw))
//        {
//            m_widget_node = node;
//            auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitInternalTasks(tn));
//            m_widget_draw = widget_draw;
//            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//            {
//                tn->internalData().get_or_create<visual::TemporaryPopUpContainer>()->addPopup([widget_draw]()
//                {
//                    ImVec2 size = ImGui::GetContentRegionAvail();
//                    widget_draw->draw(size.x,size.y);
//                    return true;

//                },(tn->getName() + " internal tasks").c_str());
//            }

//        }

//        if (MenuSelect("Infos", &(tn->getInternalStream()),m_widget_draw))
//        {
//            m_widget_node = node;
//            auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitInfos(node,&(tn->getInternalStream())));
//            m_widget_draw = widget_draw;

//            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//            {
//                tn->internalData().get_or_create<visual::TemporaryPopUpContainer>()->addPopup([widget_draw]()
//                                                                                      {
//                                                                                          ImVec2 size = ImGui::GetContentRegionAvail();
//                                                                                          widget_draw->draw(size.x,size.y);
//                                                                                          return true;

//                                                                                      },(tn->getName() + " infos").c_str());
//            }
//        }
//    }

////            if (core::BaseDataContainer::SPtr dn = std::dynamic_pointer_cast<core::BaseDataContainer>(node)) {
////                if (dn->isValid())
////                    ImGui::MenuItem("valid");
////                else
////                    ImGui::MenuItem("invalid");
////            }


//    ImGui::TreePop();
//}


class DataOutMenu : public MenuDrawer {
public:

    class DataOutElement : public MenuSelectionElement {
    public:

        DataOutElement(core::BaseDataLinkContainer::WPtr dn)
        : m_dn(dn) {}

        void draw(float w,float h) override {

            auto dn = m_dn.lock();
            if (! dn) return;

            auto data = dn->internalData().get<WidgetData>();
            if (data) data->draw(w,h);
            else {
                auto new_data = WidgetFactory::getFactory()->create(m_dn);
                if (new_data) {
                    dn->internalData().set<WidgetData>(new_data);
                    new_data->draw(w,h);
                }
            }
        }

        void * getVoid() override {
            auto dn = m_dn.lock();
            if (! dn) return NULL;
            return dn.get();
        }

    private:
        core::BaseDataLinkContainer::WPtr m_dn;
    };

    bool canCast(core::BaseNode::SPtr node) override { return std::dynamic_pointer_cast<core::TaskNode>(node)!=NULL; }

    bool isSelected(core::BaseDataLinkContainer * param, MenuSelectionDrawer * drawer) {
        return drawer->getSelectedElement() != NULL &&
               drawer->getSelectedElement()->getVoid() == param &&
               std::dynamic_pointer_cast<DataOutElement>(drawer->getSelectedElement());
    }

    void draw_tree(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::TreeNode("DataOut")) {
            core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

            for (auto it=task->getOutputData().cbegin();it!=task->getOutputData().cend();it++) {
                auto data = *it;

                bool selected = isSelected(data.get(),drawer);

                if (ImGui::Selectable(data->getName().c_str(), selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                    drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new DataOutElement(data)));
                }

                if (selected) drawer->getSelectedElement()->keep();
            }
            ImGui::TreePop();
        }
    }

    void draw_tab(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::BeginTabItem("DataOut")) {
            if (ImGui::TreeNode("DataOut")) {
                core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

                for (auto it=task->getOutputData().cbegin();it!=task->getOutputData().cend();it++) {
                    auto data = *it;

                    bool selected = isSelected(data.get(),drawer);

                    if (ImGui::Selectable(data->getName().c_str(), selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                        drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new DataOutElement(data)));
                    }

                    if (selected) drawer->getSelectedElement()->keep();
                }
                ImGui::TreePop();
            }
            ImGui::EndTabItem();
        }
    }
};

class TasksMenu : public MenuDrawer {
public:

    class TasksMenuElement : public MenuSelectionElement {
    public:

        TasksMenuElement(core::TaskNode::WPtr t)
        : m_task(t) {}

        void draw(float /*w*/,float /*h*/) override {
            auto t = m_task.lock();
            if (! t) return;

            auto & tasks = t->getTasks();


            ImGui::Text("Tasks::%s",t->getName().c_str());
            for(auto& task : tasks)
            {
                std::string taskName = task->getName();

    //            core::TaskEvent::SPtr tempEvent = core::TaskEvent::create();
                const bool taskValid = task->isRequirementMet();

                ImGui::GetWindowDrawList()->AddRectFilled(
                        ImGui::GetCursorScreenPos(),
                        ImGui::GetCursorScreenPos() + ImVec2(ImGui::CalcTextSize(taskName.c_str()).x, ImGui::GetTextLineHeight()),
                        (taskValid ? ImColor(50,150,50) : ImColor(150,50,50)), ImGui::GetTextLineHeight() * 0.25f);

                taskName = taskName + " : " + std::to_string(task->getNumberOfExecution()) + " executions";
                ImGui::TextWrapped("%s",taskName.c_str());

                ImGui::Indent();

                ImGui::Spacing();
                ImGui::TextWrapped("INPUTS :");
                for(auto& inputs : task->getInputs())
                {
                    ImGui::TextWrapped("- %s",inputs->getClassName().c_str());
                    ImGui::Indent();
    //				for(auto& link : inputs->getInputs())
    //				{
    //                    ImGui::TextWrapped("- %s",link->getName().c_str());
    //				}
                    ImGui::Unindent();

                }

                ImGui::Spacing();
                ImGui::TextWrapped("CONDITIONS :");
                for(auto& cond : task->getConditions())
                {
                    ImGui::TextWrapped("- %s",cond->getClassName().c_str());
                    ImGui::Indent();
    //				for(auto& link : inputs->getInputs())
    //				{
    //                    ImGui::TextWrapped("- %s",link->getName().c_str());
    //				}
                    ImGui::Unindent();

                }

                ImGui::Spacing();
                ImGui::TextWrapped("REQUIREMENTS :");
                for(auto& requirement : task->getRequirements())
                {
                    const bool requirementmet = requirement->canExecute();
                    ImGui::TextColored((requirementmet ?  ImColor(150,250,150) : ImColor(250,150,150)),"- %s",(requirement->getClassName() + " -> " + (requirementmet? "met" : "NOT MET !")).c_str());
                    ImGui::Indent();
    //				for(auto& link : requirement->getConcernedLinks())
    //				{
    //                    ImGui::TextWrapped("- %s", link->getName().c_str());
    //				}
                    ImGui::Unindent();

                }

                ImGui::Unindent();
                ImGui::Separator();
            }
        }

        void * getVoid() override {
            auto n = m_task.lock();
            if (!n) return NULL;
            return n.get();
        }

    private:
        core::TaskNode::WPtr m_task;
    };

    bool canCast(core::BaseNode::SPtr node) override { return std::dynamic_pointer_cast<core::TaskNode>(node)!=NULL; }

    bool isSelected(core::TaskNode * task, MenuSelectionDrawer * drawer) {
        return drawer->getSelectedElement() != NULL &&
               drawer->getSelectedElement()->getVoid() == task &&
               std::dynamic_pointer_cast<TasksMenuElement>(drawer->getSelectedElement());
    }

    void draw_tree(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

        bool selected = isSelected(task.get(),drawer);

        if (ImGui::Selectable("Tasks", selected, ImGuiSelectableFlags_AllowDoubleClick)) {
            drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new TasksMenuElement(task)));
        }

        if (selected) drawer->getSelectedElement()->keep();
    }

    void draw_tab(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::BeginTabItem("Tasks")) {

            core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

            bool selected = isSelected(task.get(),drawer);

            if (selected) drawer->getSelectedElement()->keep();
            else drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new TasksMenuElement(task)));

            ImGui::EndTabItem();
        }
    }
};

class InfoMenu : public MenuDrawer {
public:

    class InfoMenuElement : public MenuSelectionElement {
    public:

        InfoMenuElement(core::BaseNode::WPtr t)
        : m_node(t) {}

        void draw(float ,float ) override {
            auto n = m_node.lock();
            if(!n) return;

            ImGui::Text("Info::%s",n->getName().c_str());

            ImGui::Text("ClassName = %s", n->getClassName().c_str());
            ImGui::Text("Template = %s", n->getTemplateName().c_str());
            ImGui::Text("Namespace = %s", n->getNamespaceName().c_str());

            if (auto task = std::dynamic_pointer_cast<core::TaskNode>(n)) {
                ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_ReadOnly;
                ImVec2 size(ImGui::GetContentRegionAvail().x,
                            ImGui::GetContentRegionAvail().y);
                ImGui::InputTextMultiline(" ", (char*) task->getInternalStream().str().c_str(), task->getInternalStream().str().size(), size, input_text_flags);
            }
        }

        void * getVoid() override {
            auto n = m_node.lock();
            if (!n) return NULL;
            return n.get();
        }

    private:
        core::BaseNode::WPtr m_node;
    };

    bool canCast(core::BaseNode::SPtr ) override { return true; }

    bool isSelected(core::BaseNode * node, MenuSelectionDrawer * drawer) {
        return drawer->getSelectedElement() != NULL &&
               drawer->getSelectedElement()->getVoid() == node &&
               std::dynamic_pointer_cast<InfoMenuElement>(drawer->getSelectedElement());
    }

    void draw_tree(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        bool selected = isSelected(node.get(), drawer);

        if (ImGui::Selectable("Info", selected, ImGuiSelectableFlags_AllowDoubleClick)) {
            drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new InfoMenuElement(node)));
        }

        if (selected) drawer->getSelectedElement()->keep();
    }

    void draw_tab(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::BeginTabItem("Info")) {
            if (isSelected(node.get(), drawer)) drawer->getSelectedElement()->keep();
            else drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new InfoMenuElement(node)));

            ImGui::EndTabItem();
        }
    }
};

class ParamsMenu : public MenuDrawer {
public:

    class ParamsMenuElement : public MenuSelectionElement {
    public:

        ParamsMenuElement(core::BaseParameter::WPtr param)
        : m_param(param) {}

        void draw(float w,float h) override {
            auto param = m_param.lock();
            if (!param) return;

            auto data = param->internalData().get<WidgetData>();

            if (data) data->draw(w,h);
            else {
                auto new_data = WidgetFactory::getFactory()->create(param);
                if (new_data) {
                    param->internalData().set<WidgetData>(new_data);
                    new_data->draw(w,h);
                }
            }
        }

        void * getVoid() override {
            auto n = m_param.lock();
            if (!n) return NULL;
            return n.get();
        }

    private:
        core::BaseParameter::WPtr m_param;
    };

    bool canCast(core::BaseNode::SPtr ) override { return true; }

    bool isSelected(core::BaseParameter * param, MenuSelectionDrawer * drawer) {
        return drawer->getSelectedElement() != NULL &&
               drawer->getSelectedElement()->getVoid() == param &&
               std::dynamic_pointer_cast<ParamsMenuElement>(drawer->getSelectedElement());
    }

    void draw_tree(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::TreeNode("Params")) {
            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                auto params = *it;

                bool selected = isSelected(params.get(),drawer);

                if (ImGui::Selectable(params->getName().c_str(), selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                    drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new ParamsMenuElement(params)));
                }

                if (selected) drawer->getSelectedElement()->keep();
            }
            ImGui::TreePop();
        }
    }

    void draw_tab(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::BeginTabItem("Params")) {
            if (ImGui::TreeNode("Params")) {
                for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                    auto params = *it;

                    bool selected = isSelected(params.get(),drawer);

                    if (ImGui::Selectable(params->getName().c_str(), selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                        drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new ParamsMenuElement(params)));
                    }

                    if (selected) drawer->getSelectedElement()->keep();
                }
                ImGui::TreePop();
            }
            ImGui::EndTabItem();
        }
    }
};

class DataValueMenu : public MenuDrawer {
public:

    class DataValueElement : public MenuSelectionElement {
    public:

        DataValueElement(core::BaseDataContainer::WPtr dn)
        : m_dn(dn) {}

        void draw(float w,float h) override {
            auto dn = m_dn.lock();
            if (! dn) return;

            ImGui::Text("Value::%s",dn->getName().c_str());
            ImGui::Text("Validity status : %d",dn->isValid());
            auto data = dn->internalData().get<WidgetData>();
            if (data) data->draw(w,h);
            else {
                auto new_data = WidgetFactory::getFactory()->create(m_dn);
                dn->internalData().set<WidgetData>(new_data);
                new_data->draw(w,h);
            }
        }

        void * getVoid() override {
            auto n = m_dn.lock();
            if (!n) return NULL;
            return n.get();
        }

    private:
        core::BaseDataContainer::WPtr m_dn;
    };

    bool canCast(core::BaseNode::SPtr node) override {
        return std::dynamic_pointer_cast<core::BaseDataContainer>(node)!=NULL;
    }

    bool isSelected(core::BaseDataContainer * node, MenuSelectionDrawer * drawer) {
        return drawer->getSelectedElement() != NULL &&
               drawer->getSelectedElement()->getVoid() == node &&
               std::dynamic_pointer_cast<DataValueElement>(drawer->getSelectedElement());
    }

    void draw_tree(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        core::BaseDataContainer::SPtr data = std::dynamic_pointer_cast<core::BaseDataContainer>(node);
        bool selected = isSelected(data.get(),drawer);

        if (ImGui::Selectable("Value", selected, ImGuiSelectableFlags_AllowDoubleClick)) {
            drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new DataValueElement(data)));
        }

        if (selected) drawer->getSelectedElement()->keep();
    }

    void draw_tab(core::BaseNode::SPtr node, MenuSelectionDrawer * drawer) override {
        if (ImGui::BeginTabItem("Value")) {
            core::BaseDataContainer::SPtr data = std::dynamic_pointer_cast<core::BaseDataContainer>(node);

            bool selected = isSelected(data.get(),drawer);

            if (selected) drawer->getSelectedElement()->keep();
            else drawer->setMenuSelectedElement(MenuSelectionElement::SPtr(new DataValueElement(data)));

            ImGui::EndTabItem();
        }
    }
};

MenuNodeFactory * MenuNodeFactory::getInstance() {
    static MenuNodeFactory s_factory;
    return &s_factory;
}

void MenuNodeFactory::draw_as_tree(core::BaseNode::WPtr node_wptr, MenuSelectionDrawer * drawer) {
    auto node = node_wptr.lock();
    if (!node) return;

    if (ImGui::TreeNode(node->getName().c_str())) {
        for (auto it=getInstance()->m_menu_drawer.cbegin();it!=getInstance()->m_menu_drawer.cend();it++) {
            if ((*it)->canCast(node)) {
                (*it)->draw_tree(node,drawer);
            }
        }

        ImGui::TreePop();
    }
}

void MenuNodeFactory::draw_as_tabs(core::BaseNode::WPtr node_wptr, MenuSelectionDrawer * drawer) {
    auto node = node_wptr.lock();
    if (!node) return;

    for (auto it=getInstance()->m_menu_drawer.cbegin();it!=getInstance()->m_menu_drawer.cend();it++) {
        if ((*it)->canCast(node)) {
            (*it)->draw_tab(node,drawer);
        }
    }

    ImGui::Separator();
}

int m1 = MenuNodeFactory::add_menu<DataValueMenu>();
int m2 = MenuNodeFactory::add_menu<ParamsMenu>();
int m3 = MenuNodeFactory::add_menu<TasksMenu>();
int m4 = MenuNodeFactory::add_menu<InfoMenu>();
int m5 = MenuNodeFactory::add_menu<DataOutMenu>();

}
