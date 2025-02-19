#include <assist/visual/ActionMenuNodeFactory.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/model/internaldata/InternalDataHelp.h>
#include <assist/visual/ParamInternalData.h>

namespace assist::visual {



ActionMenuFactory * ActionMenuFactory::getInstance() {
    static ActionMenuFactory s_factory;
    return &s_factory;
}

class MenuOption : public ActionMenuNodeDrawer {
public:

    bool accept(core::BaseNode::SPtr node) override {
        return std::dynamic_pointer_cast<core::BaseDataNode>(node) != NULL;
    }

    void draw_tree(core::BaseNode::SPtr node) override {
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

                bool xml = n->hasFlag(core::BaseDataContainer::SAVE_XML);
                if (ImGui::Checkbox("Save Xml",&xml)) {
                    if (xml) n->addFlag(core::BaseDataContainer::SAVE_XML);
                    else n->delFlag(core::BaseDataContainer::SAVE_XML);
                }

            }

            ImGui::EndMenu();
        }
    }
};

//class ParamExporter : public ActionMenuNodeDrawer {
//public:

//    bool accept(core::BaseNode::SPtr /*node*/) override { return true; }

//    void draw_tree(core::BaseNode::SPtr node) override {
//        if (ImGui::BeginMenu("ParamExporter")) {
////            if (ImGui::BeginMenu("Params")) {
//            ImGui::PushID((long) node.get());
//            for (auto it = node->getParams().cbegin();it!=node->getParams().cend();it++) {
//                core::BaseParameter::SPtr p = *it;

//                bool in = p->internalData().has<ParamExportIn>();
//                if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
//                    if (in) p->internalData().get_or_create<ParamExportIn>();
//                    else p->internalData().clear<ParamExportIn>();
//                }

//                ImGui::SameLine();

//                bool out = p->internalData().has<ParamExportOut>();
//                if (ImGui::Checkbox((std::string("##out__") + p->getName()).c_str(),&out)) {
//                    if (out) p->internalData().get_or_create<ParamExportOut>();
//                    else p->internalData().clear<ParamExportOut>();
//                }

//                ImGui::SameLine();
//                if (ImGui::Selectable(p->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
//                  auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
//                  auto window = backend->getActiveWindow();
//                  if (window) window->addPopupWidget(WidgetFactory::getFactory()->create(p),
//                                                     node->getName() + ":" + p->getName());
//                }

//            }

//            if (core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node)) {
//                ImGui::Separator();

//                for (auto it = task->getInputLinks().cbegin();it!=task->getInputLinks().cend();it++) {
//                    auto p = *it;

//                    bool in = ! p->internalData().has<LinkHideIn>();
//                    if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
//                        if (in) p->internalData().clear<LinkHideIn>();
//                        else p->internalData().get_or_create<LinkHideIn>();
//                    }

//                    ImGui::SameLine();
//                    ImGui::Text("%s",p->getName().c_str());
//                }

//                for (auto it = task->getDataListInput().cbegin();it!=task->getDataListInput().cend();it++) {
//                    auto p = *it;

//                    bool in = ! p->internalData().has<LinkHideIn>();
//                    if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
//                        if (in) p->internalData().clear<LinkHideIn>();
//                        else p->internalData().get_or_create<LinkHideIn>();
//                    }

//                    ImGui::SameLine();
//                    ImGui::Text("%s",p->getName().c_str());
//                }

//                for (auto it = task->getOutputLinks().cbegin();it!=task->getOutputLinks().cend();it++) {
//                    auto p = *it;

//                    bool out = ! p->internalData().has<LinkHideOut>();
//                    if (ImGui::Checkbox((std::string("##out__") + p->getName()).c_str(),&out)) {
//                        if (out) p->internalData().clear<LinkHideOut>();
//                        else p->internalData().get_or_create<LinkHideOut>();
//                    }

//                    ImGui::SameLine();
//                    ImGui::Text("%s",p->getName().c_str());
//                }


//                for (auto it = task->getInOutputLinks().cbegin();it!=task->getInOutputLinks().cend();it++) {
//                    auto p = *it;

//                    bool in = ! p->internalData().has<LinkHideIn>();
//                    if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
//                        if (in) p->internalData().clear<LinkHideIn>();
//                        else p->internalData().get_or_create<LinkHideIn>();
//                    }

//                    bool out = ! p->internalData().has<LinkHideOut>();
//                    if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&out)) {
//                        if (out) p->internalData().clear<LinkHideOut>();
//                        else p->internalData().get_or_create<LinkHideOut>();
//                    }

//                    if (ImGui::Selectable((*it)->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
//                        auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
//                        auto window = backend->getActiveWindow();
//                        if (window) window->addPopupWidget(WidgetFactory::getFactory()->create((*it)),
//                                                           node->getName() + ":" + (*it)->getName());

//                    }
//                }

////                ImGui::Separator();

////                for (auto it = task->getInputSignals().cbegin();it!=task->getInputSignals().cend();it++) {
////                    auto p = *it;

////                    bool in = p->internalData().has<ParamExportIn>();
////                    if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
////                        if (in) p->internalData().get_or_create<ParamExportIn>();
////                        else p->internalData().clear<ParamExportIn>();
////                    }

////                    ImGui::SameLine();
////                    ImGui::Text("%s",p->getName().c_str());
////                }

////                for (auto it = task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
////                    auto p = *it;

////                    bool out = p->internalData().has<ParamExportOut>();
////                    if (ImGui::Checkbox((std::string("##out__") + p->getName()).c_str(),&out)) {
////                        if (out) p->internalData().get_or_create<ParamExportOut>();
////                        else p->internalData().clear<ParamExportOut>();
////                    }

////                    ImGui::SameLine();
////                    ImGui::Text("%s",p->getName().c_str());
////                }
//            }

//            ImGui::PopID();
//            ImGui::EndMenu();
//        }
//    }
//};

class TasksMenu : public ActionMenuNodeDrawer {
public:

    class TasksMenuElement : public BaseWidget {
    public:

        TasksMenuElement(core::TaskNode::WPtr t)
        : m_task(t) {}

        bool isValid() override { return m_task.lock()!=NULL; }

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

//                ImGui::Spacing();
//                ImGui::TextWrapped("CONDITIONS :");
//                for(auto& cond : task->getConditions())
//                {
//                    ImGui::TextWrapped("- %s",cond->getClassName().c_str());
//                    ImGui::Indent();
//    //				for(auto& link : inputs->getInputs())
//    //				{
//    //                    ImGui::TextWrapped("- %s",link->getName().c_str());
//    //				}
//                    ImGui::Unindent();

//                }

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

    void draw_tree(core::BaseNode::SPtr node) override {
        core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node);

        if (ImGui::Selectable("Tasks", false, ImGuiSelectableFlags_AllowDoubleClick)) {
            auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
            auto window = backend->getActiveWindow();
            if (window) window->addPopupWidget(BaseWidget::SPtr(new TasksMenuElement(task)), task->getName() + ":tasks");
        }
    }
};

class InfoMenu : public ActionMenuNodeDrawer {
public:

    class InfoMenuElement : public BaseWidget {
    public:

        InfoMenuElement(core::BaseNode::WPtr t)
        : m_node(t) {}

        bool isValid() { return m_node.lock()!=NULL; }

        void draw(float ,float ) override {
            auto n = m_node.lock();
            if(!n) return;

            ImGui::Text("Info::%s",n->getName().c_str());

            ImGui::Text("ClassName = %s", n->getClassName().c_str());
            ImGui::Text("Template = %s", n->getTemplateName().c_str());
            ImGui::Text("Namespace = %s", n->getNamespaceName().c_str());
            ImGui::Text("Id = %lu", n->getId());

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

    void draw_tree(core::BaseNode::SPtr node) override {
        if (ImGui::Selectable("Info", false, ImGuiSelectableFlags_AllowDoubleClick)) {
            auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
            auto window = backend->getActiveWindow();
            if (window) window->addPopupWidget(BaseWidget::SPtr(new InfoMenuElement(node)), node->getName() + ":info");
        }
    }
};

class ParamsMenu : public ActionMenuNodeDrawer {
public:

    bool accept(core::BaseNode::SPtr ) override { return true; }

    void draw_tree(core::BaseNode::SPtr node) override {
        if (ImGui::BeginMenu("Params")) {
            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
                auto params = *it;

                if (ImGui::Selectable(params->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
                    auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
                    auto window = backend->getActiveWindow();
                    if (window) window->addPopupWidget(WidgetFactory::getFactory()->create(params),
                                                       node->getName() + ":" + params->getName());

                    ImGui::EndMenu();
                }
            }
            ImGui::EndMenu();
        }
    }
};

class DataValueMenu : public ActionMenuNodeDrawer {
public:

    bool accept(core::BaseNode::SPtr node) override { return std::dynamic_pointer_cast<core::BaseDataContainer>(node)!=NULL; }

    void draw_tree(core::BaseNode::SPtr node) override {
        core::BaseDataContainer::SPtr data = std::dynamic_pointer_cast<core::BaseDataContainer>(node);

        if (ImGui::Selectable("Value", false, ImGuiSelectableFlags_AllowDoubleClick)) {
            auto backend = core::Context::getRootContext()->internalData().get_or_create<visual::Backend>();
            auto window = backend->getActiveWindow();
            if (window) window->addPopupWidget(WidgetFactory::getFactory()->create(data),
                                               node->getName() + ":value");
        }
    }
};

class SignalHandler : public ActionMenuNodeDrawer {
public:

    bool accept(core::BaseNode::SPtr /*node*/) override { return true; }

    void showSignalMenu(core::BaseSignalOut * sig) {
        if (ImGui::BeginMenu(sig->getName().c_str())) {
            if (sig->getRequirements().size()) {
                if (ImGui::BeginMenu("Test Requirement")) {
                    for (auto req: sig->getRequirements()) {
                        ImGui::MenuItem(req->getClassName().c_str());
                    }
                    ImGui::EndMenu();
                }
            }

            if (sig->getInputs().size()) {
                if (ImGui::BeginMenu("Notify Inputs")) {
                    for (auto req: sig->getInputs()) {
                        ImGui::MenuItem(req->getClassName().c_str());
                    }
                    ImGui::EndMenu();
                }
            }

            if (sig->getExecMap().size()) {
                if (ImGui::BeginMenu("Exec Task")) {
                    for (auto in: sig->getExecMap()) {
                        for (auto t : in.second) {
                            ImGui::MenuItem(t->getName().c_str());
                        }
                    }
                    ImGui::EndMenu();
                }
            }

            ImGui::EndMenu();
        }
    }

    void draw_tree(core::BaseNode::SPtr node) override {
        if (ImGui::BeginMenu("SignalHandler")) {
            ImGui::PushID((long) node.get());

            if (core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node)) {
                if (ImGui::BeginMenu("Signals")) {
                    for (auto it = task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
                        showSignalMenu((*it).get());
                    }
                    ImGui::EndMenu();
                }

//                showSignalMenu(task->signal_connection.get());
//                showSignalMenu(task->signal_disconnection.get());
            }

//            for (auto it = node->getParams().cbegin();it!=node->getParams().cend();it++) {
//                core::BaseParameter::SPtr p = *it;

//                bool in = p->hasFlag(core::BaseParameter::EXPORT_IN);
//                if (ImGui::Checkbox((std::string("##in__") + p->getName()).c_str(),&in)) {
//                    if (in) p->addFlag(core::BaseParameter::EXPORT_IN);
//                    else p->delFlag(core::BaseParameter::EXPORT_IN);
//                }

//                ImGui::SameLine();

//                bool out = p->hasFlag(core::BaseParameter::EXPORT_OUT);
//                if (ImGui::Checkbox((std::string("##out__") + p->getName()).c_str(),&out)) {
//                    if (out) p->addFlag(core::BaseParameter::EXPORT_OUT);
//                    else p->delFlag(core::BaseParameter::EXPORT_OUT);
//                }

//                ImGui::SameLine();
//                if (ImGui::Selectable(p->getName().c_str(), false, ImGuiSelectableFlags_AllowDoubleClick)) {
//                  res = WidgetFactory::getFactory()->create(p);
//                }

//            }

            ImGui::PopID();
            ImGui::EndMenu();
        }
    }
};


//class SignalExporter : public ActionMenuNodeDrawer {
//public:

//    bool accept(core::BaseNode::SPtr node) override {
//        return std::dynamic_pointer_cast<core::TaskNode>(node)!=NULL;
//    }

//    void draw_tree(core::BaseNode::SPtr node) override {
//        if (ImGui::BeginMenu("SignalHandler")) {
//            ImGui::PushID((long) node.get());

//            if (core::TaskNode::SPtr task = std::dynamic_pointer_cast<core::TaskNode>(node)) {
//                if (ImGui::BeginMenu("Signals")) {
//                    for (auto it = task->getOutputSignals().cbegin();it!=task->getOutputSignals().cend();it++) {
//                        bool exp = ! (*it)->internalData().has<LinkHideOut>();
//                        if (ImGui::Checkbox((*it)->getName().c_str(),&exp)) {
//                            if (exp) (*it)->internalData().clear<LinkHideOut>();
//                            else (*it)->internalData().get_or_create<LinkHideOut>();
//                        }
//                    }
//                    ImGui::EndMenu();
//                }
//            }

//            ImGui::PopID();
//            ImGui::EndMenu();
//        }
//    }
//};

class PinWidget : public ActionMenuPinDrawer {
public:

    bool accept(core::BaseConnectable::SPtr pin) override {
        return std::dynamic_pointer_cast<core::BaseDataContainer>(pin)!=NULL;
    }

    BaseWidget::SPtr draw_tree(core::BaseConnectable::SPtr pin) override {
        if (ImGui::Selectable("Widget")) {
            auto d = std::dynamic_pointer_cast<core::BaseDataContainer>(pin);
            return WidgetFactory::getFactory()->create(d);
        }

        return NULL;
    }
};

class PinValue : public ActionMenuPinDrawer {
public:

    bool accept(core::BaseConnectable::SPtr pin) override {
        return std::dynamic_pointer_cast<core::BaseDataContainer>(pin)!=NULL;
    }

    BaseWidget::SPtr draw_tree(core::BaseConnectable::SPtr pin) override {
        auto d = std::dynamic_pointer_cast<core::BaseDataContainer>(pin);
        if (ImGui::BeginMenu("Value")) {
            const std::string & value = d->getValueString();
            ImGui::InputTextMultiline("##ValueDataPin",(char*) value.c_str(),value.size(),ImVec2(400,400),ImGuiInputTextFlags_ReadOnly);

            ImGui::EndMenu();
        }

        return NULL;
    }
};

class PinLinkValue : public ActionMenuPinDrawer {
public:

    bool accept(core::BaseConnectable::SPtr pin) override {
        return std::dynamic_pointer_cast<core::BaseDataContainer>(pin)!=NULL;
    }

    BaseWidget::SPtr draw_tree(core::BaseConnectable::SPtr pin) override {
        auto l = std::dynamic_pointer_cast<core::BaseDataContainer>(pin);
        if (l->hasInput() || l->hasOutput()) {
            std::vector<core::BaseConnectable*> c;
            l->getInputs(c);
            l->getOutputs(c);

            if (ImGui::BeginMenu("Value")) {
                for (unsigned i=0;i<c.size();i++) {
                    if (auto data = dynamic_cast<core::BaseDataContainer*>(c[i])) {
                        const std::string & value = data->getValueString();
                        ImGui::InputTextMultiline("##ValueLinkPin",(char*) value.c_str(),value.size(),ImVec2(400,400), ImGuiInputTextFlags_ReadOnly);
                    }
                }
                ImGui::EndMenu();
            }
        }

        return NULL;
    }
};

class NodeNote : public ActionMenuNodeDrawer {
public:

    bool accept(core::BaseNode::SPtr ) override { return true; }

    static inline int InputDataCallback(ImGuiInputTextCallbackData* data) {
        // Resize string callback
        core::BaseNode * node = (core::BaseNode*)data->UserData;

        if (data->BufTextLen <= 0) {
            node->internalData().clear<core::InternalDataHelp>();
            node->internalData().clear_from_xml<core::InternalDataHelp>();
        } else {
            node->internalData().get_or_create<core::InternalDataHelp>()->d_help.setValue(data->Buf);
        }
        return 0;
    }

    void draw_tree(core::BaseNode::SPtr node) override {
        if (ImGui::BeginMenu("Note")) {
            auto help = node->internalData().get_from_xml<core::InternalDataHelp>();

            std::string buf;
            if (help) buf = help->d_help.getValue();
            buf.resize(buf.size()+256);

            ImGui::InputTextMultiline("##NodeNote",buf.data(),buf.size(),ImVec2(400,400),
                                      ImGuiInputTextFlags_AllowTabInput|ImGuiInputTextFlags_CallbackAlways,InputDataCallback,node.get());

            ImGui::EndMenu();
        }
    }

};


//class PinHelp : public ActionMenuPinDrawer {
//public:

//    bool accept(core::BaseConnectable::SPtr ) override { return true; }

//    BaseWidgetData::SPtr draw_tree(core::BaseConnectable::SPtr pin) override {
//        if (ImGui::BeginMenu("Help")) {
//            auto help = pin->internalData().get<core::InternalDataHelp>().lock();

//            if (help) {
//                m_buf.resize(help->d_help.getValue().size()+BUFFER_REDRAW_SIZE);
//                strcpy(m_buf.data(),help->d_help.getValue().c_str());
//            } else {
//                m_buf.resize(BUFFER_REDRAW_SIZE);
//            }

//            if (ImGui::InputTextMultiline("##HelpLinkPin",m_buf.data(),m_buf.size(),ImVec2(400,400))) {
//                std::string msg(m_buf.data());
//                if (msg.empty())  pin->internalData().clear<core::InternalDataHelp>();
//                else if (help) help->d_help.setValue(m_buf.data());
//                else pin->internalData().get_or_create<core::InternalDataHelp>()->d_help.setValue(m_buf.data());
//            }

//            ImGui::EndMenu();
//        }

//        return NULL;
//    }

//private:
//    std::vector<char> m_buf;
//};

int menu_node = ActionMenuFactory::ActionMenuCreator()
.add_menu_node<MenuOption>()
.add_menu_node<DataValueMenu>()
//.add_menu<ParamsMenu>()
.add_menu_node<TasksMenu>()
.add_menu_node<InfoMenu>()
//.add_menu_node<SignalHandler>()
//.add_menu_node<ParamExporter>()
.add_menu_pin<PinWidget>()
.add_menu_pin<PinValue>()
.add_menu_pin<PinLinkValue>()
.add_menu_node<NodeNote>()
//.add_menu_node<SignalExporter>()
//.add_menu_pin<PinHelp>()
;

}
