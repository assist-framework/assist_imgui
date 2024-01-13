#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/utils/MenuNodeFactory.h>

namespace assist::visual {

#define MINIMUM_SPLITTER_WIDTH 1

inline static bool comboSelection(const std::vector<std::string> & input, unsigned & preview, std::string comboText)
{

    if (input.empty())
        return false;

    if (preview>=input.size()) preview = 0;

    // Create the dropdown list
    // Using the generic BeginCombo() API, you have full control over how to display the combo contents.
    // (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
    // stored in the object itself, etc.)
    unsigned item_current_idx = preview; // Here we store our selection data as an index.
    bool hasSelected = false;
    const char* combo_preview_value = input[preview].c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
    if (ImGui::BeginCombo(comboText.c_str(), combo_preview_value, 0))
    {
        for (unsigned n = 0; n < input.size(); n++)
        {
            const bool is_selected = (item_current_idx == n);
            if (ImGui::Selectable((input[n].empty()) ? "None" : input[n].c_str(), is_selected))
            {
                item_current_idx = n;
                hasSelected = true;
            }

            // Set the initial focus when opening the combo (scrolling + keyboard navigation focus)
            if (is_selected)
                ImGui::SetItemDefaultFocus();
        }
        ImGui::EndCombo();
    }
    preview = item_current_idx;
    return hasSelected;
}

class TemporaryPopUp
{
public:

	typedef std::shared_ptr<TemporaryPopUp> SPtr;

	TemporaryPopUp(std::function<bool()> drawFunc, std::string name) : m_drawFunction(drawFunc), m_name(name), m_draw(true) {}
	~TemporaryPopUp()
	{ std::cout<<"POPUP "<<getName()<<" deleting..."<<std::endl; };



	void draw()
	{
		if (!ImGui::Begin(m_name.c_str(), &m_draw))
		{
			ImGui::End();
			return;
		}
		m_draw &= m_drawFunction();
		ImGui::End();
	}

    const std::string & getName() const { return m_name; }

	bool closed() const { return !m_draw; }

	static SPtr create(std::function<bool()> drawFunc, std::string name) {return SPtr(new TemporaryPopUp(drawFunc,name));}

private:
	std::function<bool()> m_drawFunction;
	std::string m_name;
	bool m_draw;
};

class TemporaryPopUpContainer : public core::InternalDataContainer::InternalData
{
public:
	TemporaryPopUpContainer() = default;
	~TemporaryPopUpContainer() = default;

	void doCycle()
	{
		deletePopups();
		drawPopups();
	}

	void addPopup(std::function<bool()> drawFunc, std::string name)
	{
		for(auto popups : m_popups)
		{
			if (popups->getName() == name)
			{
				std::cout << "Popup wih name " << name << " already exists" << std::endl;
				return;
			}
		}
		std::cout << "Adding popup wih name " << name << std::endl;

		m_popups.insert(TemporaryPopUp::create(drawFunc,name));
	}

	void addPopup(TemporaryPopUp::SPtr popup)
	{
		for(auto popups : m_popups)
		{
			if (popups->getName() == popup->getName())
			{
				std::cout << "Popup wih name " << popup->getName() << " already exists" << std::endl;
				return;
			}
		}
		std::cout << "Adding popup wih name " << popup->getName() << std::endl;

		m_popups.insert(popup);
	}

	void removePopup(TemporaryPopUp::SPtr popup)
	{
		m_popups.erase(popup);
	}

private:

	void drawPopups() const
	{
		for(auto popup : m_popups)
			popup->draw();
	}

	void deletePopups()
	{
		std::set<TemporaryPopUp::SPtr> livingPopups;
		for(auto popup : m_popups)
		{
			if(!popup->closed())
				livingPopups.insert(popup);
		}
		m_popups = livingPopups;
	}

	std::set<TemporaryPopUp::SPtr> m_popups;

};

//class BaseWidgetSplitDrawer {
//public:
//    typedef std::shared_ptr<BaseWidgetSplitDrawer> SPtr;

//    virtual void draw(float w,float h) = 0;

//    virtual const char * getName() = 0;

//    virtual const void * getVoid() const = 0;

//};

//class WidgetSplitValueDrawer : public BaseWidgetSplitDrawer {
//public:

//    WidgetSplitValueDrawer(core::BaseDataContainer::WPtr d)
//    : m_dn(d) {}

//    void draw(float w,float h) {
//        auto dn = m_dn.lock();
//        if (! dn) return;

//        ImGui::Text("Validity status : %d",dn->isValid());
//        auto data = dn->internalData().get<WidgetData>();
//        if (data) data->draw(w,h);
//        else {
//            auto new_data = WidgetFactory::getFactory()->create(m_dn);
//            dn->internalData().set<WidgetData>(new_data);
//            new_data->draw(w,h);
//        }
//    }

//    const char * getName() override {
//        return "Value";
//    }

//    const void * getVoid() const override {
//        auto dn = m_dn.lock();
//        if (! dn) return NULL;
//        return dn.get();
//    }


//private:
//    core::BaseDataContainer::WPtr m_dn;
//};

//class WidgetSplitDataOutDrawer : public BaseWidgetSplitDrawer  {
//public:

//    WidgetSplitDataOutDrawer(core::BaseDataLinkContainer::WPtr d)
//    : m_dn(d) {}

//    void draw(float w,float h) {
//        auto dn = m_dn.lock();
//        if (! dn) return;

//        auto data = dn->internalData().get<WidgetData>();
//        if (data) data->draw(w,h);
//        else {
//            auto new_data = WidgetFactory::getFactory()->create(m_dn);
//            dn->internalData().set<WidgetData>(new_data);
//            new_data->draw(w,h);
//        }
//    }

//    const char * getName() override {
//        auto dn = m_dn.lock();
//        if (! dn) return "";
//        return dn->getName().c_str();
//    }

//    const void * getVoid() const override {
//        auto dn = m_dn.lock();
//        if (! dn) return NULL;
//        return dn.get();
//    }

//private:
//    core::BaseDataLinkContainer::WPtr m_dn;
//};

//class WidgetSplitInternalTasks : public BaseWidgetSplitDrawer {
//public:

//    WidgetSplitInternalTasks(core::TaskNode::WPtr d)
//    : m_task(d) {}

//    void draw(float /*w*/,float /*h*/)
//	{
//        auto t = m_task.lock();
//        if (! t) return;

//        auto & tasks = t->getTasks();

//		for(auto& task : tasks)
//		{
//            std::string taskName = task->getName();

////            core::TaskEvent::SPtr tempEvent = core::TaskEvent::create();
//            const bool taskValid = task->isRequirementMet();

//			ImGui::GetWindowDrawList()->AddRectFilled(
//					ImGui::GetCursorScreenPos(),
//					ImGui::GetCursorScreenPos() + ImVec2(ImGui::CalcTextSize(taskName.c_str()).x, ImGui::GetTextLineHeight()),
//					(taskValid ? ImColor(50,150,50) : ImColor(150,50,50)), ImGui::GetTextLineHeight() * 0.25f);

//			taskName = taskName + " : " + std::to_string(task->getNumberOfExecution()) + " executions";
//            ImGui::TextWrapped("%s",taskName.c_str());

//			ImGui::Indent();

//			ImGui::Spacing();
//			ImGui::TextWrapped("INPUTS :");
//			for(auto& inputs : task->getInputs())
//			{
//                ImGui::TextWrapped("- %s",inputs->getClassName().c_str());
//				ImGui::Indent();
////				for(auto& link : inputs->getInputs())
////				{
////                    ImGui::TextWrapped("- %s",link->getName().c_str());
////				}
//				ImGui::Unindent();

//			}

//            ImGui::Spacing();
//            ImGui::TextWrapped("CONDITIONS :");
//            for(auto& cond : task->getConditions())
//            {
//                ImGui::TextWrapped("- %s",cond->getClassName().c_str());
//                ImGui::Indent();
////				for(auto& link : inputs->getInputs())
////				{
////                    ImGui::TextWrapped("- %s",link->getName().c_str());
////				}
//                ImGui::Unindent();

//            }

//			ImGui::Spacing();
//			ImGui::TextWrapped("REQUIREMENTS :");
//			for(auto& requirement : task->getRequirements())
//			{
//                const bool requirementmet = requirement->canExecute();
//                ImGui::TextColored((requirementmet ?  ImColor(150,250,150) : ImColor(250,150,150)),"- %s",(requirement->getClassName() + " -> " + (requirementmet? "met" : "NOT MET !")).c_str());
//				ImGui::Indent();
////				for(auto& link : requirement->getConcernedLinks())
////				{
////                    ImGui::TextWrapped("- %s", link->getName().c_str());
////				}
//				ImGui::Unindent();

//			}

//			ImGui::Unindent();
//			ImGui::Separator();
//		}
//    }

//    const char * getName() override {
//        return "InternalTasks";
//    }

//    const void * getVoid() const override {
//        auto t = m_task.lock();
//        if (! t) return NULL;
//        return t.get();
//    }

//private:
//    core::TaskNode::WPtr m_task;
//};

//class WidgetSplitInfos : public BaseWidgetSplitDrawer {
//public:

//    WidgetSplitInfos(core::BaseNode::WPtr n, const std::stringstream * d)
//    : m_node(n)
//    , m_ss(d)
//    {}

//    void draw(float /*w*/,float /*h*/)
//	{
//        auto n = m_node.lock();
//        if(!n) return;

//        ImGui::Text("ClassName = %s", n->getClassName().c_str());
//        ImGui::Text("Template = %s", n->getTemplateName().c_str());
//        ImGui::Text("Namespace = %s", n->getNamespaceName().c_str());
//        ImGui::Separator();
//        ImGui::Text("%s", m_ss->str().c_str());
//    }

//    const char * getName() override {
//        return "Infos";
//    }

//    const void * getVoid() const override { return m_ss; }

//private:
//    core::BaseNode::WPtr m_node;
//	const std::stringstream* m_ss;
//};

//class WidgetSplitParamsDrawer : public BaseWidgetSplitDrawer {
//public:

//    WidgetSplitParamsDrawer(core::BaseParameter::WPtr d)
//    : m_params(d) {}

//    void draw(float w,float h) {
//        auto param = m_params.lock();
//        if (!param) return;

//        auto data = param->internalData().get<WidgetData>();

//        if (data == NULL) {
//            auto new_data = WidgetFactory::getFactory()->create(m_params);
//            param->internalData().set<WidgetData>(new_data);
//            data = new_data;
//        }

//        data->draw(w,h);
//    }

//    const char * getName() override {
//        auto t = m_params.lock();
//        if (! t) return "";
//        return t->getName().c_str();
//    }

//    const void * getVoid() const override {
//        auto t = m_params.lock();
//        if (! t) return NULL;
//        return t.get();
//    }

//private:
//    core::BaseParameter::WPtr m_params;
//};

static inline bool Splitter(const char * splitter_name, bool split_vertically, float thickness, float* size1, float* size2, float min_size1, float min_size2, float splitter_long_axis_size = -1.0f)
{
    using namespace ImGui;
    ImGuiContext& g = *GImGui;
    ImGuiWindow* window = g.CurrentWindow;
    ImGuiID id = window->GetID(splitter_name);
    ImRect bb;
    bb.Min = window->DC.CursorPos + (split_vertically ? ImVec2(*size1, 0.0f) : ImVec2(0.0f, *size1));
    bb.Max = bb.Min + CalcItemSize(split_vertically ? ImVec2(thickness, splitter_long_axis_size) : ImVec2(splitter_long_axis_size, thickness), 0.0f, 0.0f);
    return SplitterBehavior(bb, id, split_vertically ? ImGuiAxis_X : ImGuiAxis_Y, size1, size2, min_size1, min_size2, 0.0f);
}

//static bool MenuSelect(const char* name, const void * data, BaseWidgetSplitDrawer::SPtr & m_widget_draw) {
//    return ImGui::Selectable(name, (m_widget_draw!=NULL && m_widget_draw->getVoid() == data),ImGuiSelectableFlags_AllowDoubleClick);
//}



//static inline void drawSelectedNode(core::BaseNode::WPtr nodewptr, core::BaseNode::WPtr & m_widget_node, BaseWidgetSplitDrawer::SPtr & m_widget_draw) {
//    auto node = nodewptr.lock();
//    if (!node) {
//        m_widget_node = core::BaseNode::WPtr();
//        m_widget_draw = NULL;
//        return;
//    }

//    if (ImGui::TreeNode(node->getName().c_str())) {
//        if (core::BaseDataContainer::SPtr dn = std::dynamic_pointer_cast<core::BaseDataContainer>(node)) {
//            if (MenuSelect("Value",dn.get(),m_widget_draw)) {
//                m_widget_node = node;
//                auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitValueDrawer(dn));
//                m_widget_draw = widget_draw;

//                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                {
//                    TemporaryPopUpContainer * popup = node->internalData().get_or_create<visual::TemporaryPopUpContainer>();

//                    popup->addPopup([widget_draw]() {
//                        ImVec2 size = ImGui::GetContentRegionAvail();
//                        widget_draw->draw(size.x,size.y);
//                        return true;
//                    },("Data node " + dn->getName() + " value" ).c_str());
//                }
//            }
//        }

//        if (ImGui::TreeNode("Params")) {
//            for (auto it=node->getParams().cbegin();it!=node->getParams().cend();it++) {
//                auto params = *it;

//                if (MenuSelect(params->getName().c_str(),params.get(),m_widget_draw)) {
//                    m_widget_node = node;
//                    auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitParamsDrawer(params));
//                    m_widget_draw = widget_draw;

//                    if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                    {
//                        TemporaryPopUpContainer * popup = node->internalData().get_or_create<visual::TemporaryPopUpContainer>();

//                        popup->addPopup([widget_draw]() {
//                            ImVec2 size = ImGui::GetContentRegionAvail();
//                            widget_draw->draw(size.x,size.y);
//                            return true;
//                        },(node->getName() + " param : " + params->getName()).c_str());
//                    }
//                }
//            }
//            ImGui::TreePop();
//        }

//        if (core::TaskNode::SPtr tn = std::dynamic_pointer_cast<core::TaskNode>(node))
//        {
//            const std::set<core::BaseDataLinkContainer::SPtr> & outData = tn->getOutputData();
//            if(outData.size())
//            {
//                if (ImGui::TreeNode("DataOut")) {
//                    for (core::BaseDataLinkContainer::SPtr dataOut : outData)
//                    {
//                        if (MenuSelect(dataOut->getName().c_str(),dataOut.get(),m_widget_draw))
//                        {
//                            m_widget_node = node;
//                            auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitDataOutDrawer(dataOut));
//                            m_widget_draw = widget_draw;

//                            std::cout<<"Drawing dataout : "<<dataOut->getName()<<std::endl;

//                            if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                            {
//                                std::cout<<"Dataout is double clicked !"<<std::endl;

//                                tn->internalData().get_or_create<visual::TemporaryPopUpContainer>()->addPopup([widget_draw]()
//                                                                                                      {
//                                                                                                          ImVec2 size = ImGui::GetContentRegionAvail();
//                                                                                                          widget_draw->draw(size.x,size.y);
//                                                                                                          return true;

//                                                                                                      },(tn->getName() + " data out : " + dataOut->getName()).c_str());
//                            }
//                        }
//                    }
//                    ImGui::TreePop();
//                }
//            }

//            if (MenuSelect("Internal Task", tn.get(),m_widget_draw))
//            {
//                m_widget_node = node;
//                auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitInternalTasks(tn));
//                m_widget_draw = widget_draw;
//                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                {
//                    tn->internalData().get_or_create<visual::TemporaryPopUpContainer>()->addPopup([widget_draw]()
//                    {
//                        ImVec2 size = ImGui::GetContentRegionAvail();
//                        widget_draw->draw(size.x,size.y);
//                        return true;

//                    },(tn->getName() + " internal tasks").c_str());
//                }

//            }

//            if (MenuSelect("Infos", &(tn->getInternalStream()),m_widget_draw))
//            {
//                m_widget_node = node;
//                auto widget_draw = visual::BaseWidgetSplitDrawer::SPtr(new visual::WidgetSplitInfos(node,&(tn->getInternalStream())));
//                m_widget_draw = widget_draw;

//                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
//                {
//                    tn->internalData().get_or_create<visual::TemporaryPopUpContainer>()->addPopup([widget_draw]()
//                                                                                          {
//                                                                                              ImVec2 size = ImGui::GetContentRegionAvail();
//                                                                                              widget_draw->draw(size.x,size.y);
//                                                                                              return true;

//                                                                                          },(tn->getName() + " infos").c_str());
//                }
//            }
//        }

////            if (core::BaseDataContainer::SPtr dn = std::dynamic_pointer_cast<core::BaseDataContainer>(node)) {
////                if (dn->isValid())
////                    ImGui::MenuItem("valid");
////                else
////                    ImGui::MenuItem("invalid");
////            }


//        ImGui::TreePop();
//    }
//}


}
