#include <assist/visual/MenuNodeFactory.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {

class MenuOption : public MenuDrawer {
public:

    bool accept(core::BaseNode::SPtr node) override {
        return std::dynamic_pointer_cast<core::BaseDataNode>(node) != NULL;

//        return true;
    }

    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
        if (ImGui::BeginMenu("Option")) {

//            bool show_gui = node_gui->getShowWidget(getContextId());
//            if (ImGui::Checkbox("Show Widget",&show_gui)) {
//                node_gui->setShowWidget(getContextId(),show_gui);
//            }

            core::BaseDataNode::SPtr n = std::dynamic_pointer_cast<core::BaseDataNode>(node);
            if (n!=NULL) {
                bool save = n->saveValue();
                if (ImGui::Checkbox("Save",&save)) {
                    n->setSaveValue(save);
                }
            }

            ImGui::EndMenu();
        }

        return NULL;
    }
};


//class DataOutMenu : public MenuDrawer {
//public:

//    bool accept(core::BaseNode::SPtr node) override {
//        auto t = std::dynamic_pointer_cast<core::TaskNode>(node);
//        if (t == NULL) return false;
//        if (t->getOutputData().empty()) return false;
//        return true;
//    }

//    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
//        if (ImGui::TreeNode("DataOut")) {
//            core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

//            for (auto it=task->getOutputData().cbegin();it!=task->getOutputData().cend();it++) {
//                auto data = *it;

//                if (ImGui::Selectable(data->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
//                    ImGui::TreePop();
//                    return WidgetFactory::getFactory()->create(data);
//                }
//            }
//            ImGui::TreePop();
//        }

//        return NULL;
//    }
//};

class ParamExporter : public MenuDrawer {
public:

    bool accept(core::BaseNode::SPtr /*node*/) override { return true; }

    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
        BaseWidgetData::SPtr res = NULL;
        if (ImGui::BeginMenu("ParamExporter")) {
//            if (ImGui::BeginMenu("Params")) {
            ImGui::PushID((long) node.get());
            for (auto it = node->getParams().cbegin();it!=node->getParams().cend();it++) {
                core::BaseParameter::SPtr p = *it;

                bool in = p->hasFlag(core::BaseParameter::EXPORT_IN);
                if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
                    if (in) p->addFlag(core::BaseParameter::EXPORT_IN);
                    else p->delFlag(core::BaseParameter::EXPORT_IN);
                }

                ImGui::SameLine();

                bool out = p->hasFlag(core::BaseParameter::EXPORT_OUT);
                if (ImGui::Checkbox((std::string("##out__") + p->getName()).c_str(),&out)) {
                    if (out) p->addFlag(core::BaseParameter::EXPORT_OUT);
                    else p->delFlag(core::BaseParameter::EXPORT_OUT);
                }

                ImGui::SameLine();
                if (ImGui::Selectable(p->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
                  res = WidgetFactory::getFactory()->create(p);
                }

            }

            ImGui::PopID();
            ImGui::EndMenu();
        }

        return res;
    }
};

class TasksMenu : public MenuDrawer {
public:

    class TasksMenuElement : public BaseWidgetData {
    public:

        TasksMenuElement(core::TaskNode::WPtr t)
        : m_task(t) {}

        bool isValid() override { return m_task.lock()!=NULL; }

        std::string getPathName() const override {
            auto t = m_task.lock();
            if (! t) return "Error";

            return t->getName() + "::" + "Tasks";
        }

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

    private:
        core::TaskNode::WPtr m_task;
    };

    bool accept(core::BaseNode::SPtr node) override { return std::dynamic_pointer_cast<core::TaskNode>(node)!=NULL; }

    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
        core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

        if (ImGui::Selectable("Tasks", false, ImGuiSelectableFlags_AllowDoubleClick)) {
            return BaseWidgetData::SPtr(new TasksMenuElement(task));
        }

        return NULL;
    }
};

class InfoMenu : public MenuDrawer {
public:

    class InfoMenuElement : public BaseWidgetData {
    public:

        InfoMenuElement(core::BaseNode::WPtr t)
        : m_node(t) {}

        std::string getPathName() const override {
            auto t = m_node.lock();
            if (! t) return "Error";

            return t->getName() + "::" + "Info";
        }

        bool isValid() { return m_node.lock()!=NULL; }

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
                ImGui::InputTextMultiline("##Stream", (char*) task->getInternalStream().str().c_str(), task->getInternalStream().str().size(), size, input_text_flags);
            }
        }

    private:
        core::BaseNode::WPtr m_node;
    };

    bool accept(core::BaseNode::SPtr ) override { return true; }

    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
        if (ImGui::Selectable("Info", false, ImGuiSelectableFlags_AllowDoubleClick)) {
            return BaseWidgetData::SPtr(new InfoMenuElement(node));
        }

        return NULL;
    }
};

class ParamsMenu : public MenuDrawer {
public:

    bool accept(core::BaseNode::SPtr ) override { return true; }

    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
//        if (ImGui::TreeNode("Params")) {
        if (ImGui::BeginMenu("Params")) {
            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                auto params = *it;

                if (ImGui::Selectable(params->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
//                    ImGui::TreePop();
                    ImGui::EndMenu();
                    return WidgetFactory::getFactory()->create(params);
                }


            }
//            ImGui::TreePop();
            ImGui::EndMenu();
        }

        return NULL;
    }
};

class DataValueMenu : public MenuDrawer {
public:

    bool accept(core::BaseNode::SPtr node) override { return std::dynamic_pointer_cast<core::BaseDataContainer>(node)!=NULL; }

    BaseWidgetData::SPtr draw_tree(core::BaseNode::SPtr node) override {
        core::BaseDataContainer::SPtr data = std::dynamic_pointer_cast<core::BaseDataContainer>(node);

        if (ImGui::Selectable("Value", false, ImGuiSelectableFlags_AllowDoubleClick)) {
            return WidgetFactory::getFactory()->create(data);
        }

        return NULL;
    }
};

MenuNodeFactory * MenuNodeFactory::getInstance() {
    static MenuNodeFactory s_factory;
    return &s_factory;
}

int menu_node = MenuNodeFactory::MenuNodeCreator()
.add_menu<MenuOption>()
.add_menu<DataValueMenu>()
//.add_menu<ParamsMenu>()
.add_menu<TasksMenu>()
.add_menu<InfoMenu>()
//.add_menu<DataOutMenu>()
.add_menu<ParamExporter>()
;

}
