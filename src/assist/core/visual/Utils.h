#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/type/vector.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <imfilebrowser.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {

#define MINIMUM_SPLITTER_WIDTH 1

inline static bool comboSelection(const std::vector<std::string> & input, unsigned & preview, std::string comboText)
{

    if (input.empty())
        return false;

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
            if (ImGui::Selectable(input[n].c_str(), is_selected))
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

class WidgetSplitterContainer {
public:
    virtual void deselectWidget() = 0;

};

class BaseWidgetSplitDrawer {
public:
    typedef std::shared_ptr<BaseWidgetSplitDrawer> SPtr;

    virtual void draw(float w,float h) = 0;

    virtual const char * getName() = 0;

    virtual const void * getVoid() const = 0;

};

class WidgetSplitValueDrawer : public BaseWidgetSplitDrawer, public core::DataListener {
public:

    WidgetSplitValueDrawer(WidgetSplitterContainer * c, core::BaseDataContainer * d)
    : m_container(c)
    , m_dn(d) {
        m_dn->addListener(this);
    }

    virtual ~WidgetSplitValueDrawer() {
        if (m_dn)
            m_dn->delListener(this);
    }

    void draw(float w,float h) {
        auto data = m_dn->internalData().get<WidgetData>();
        if (data) data->draw(w,h);
        else {
            auto new_data = WidgetFactory::getFactory()->create(m_dn);
            m_dn->internalData().set<WidgetData>(new_data);
            new_data->draw(w,h);
        }
    }

    void notify_data(core::TaskEvent::UPtr& ) {}

    void notify_data_deleted(core::BaseDataContainer * ) {
        m_dn = NULL;
        m_container->deselectWidget();
    }

    const char * getName() override {
        return "Value";
    }

    const void * getVoid() const override { return m_dn; }


private:
    WidgetSplitterContainer * m_container;
    core::BaseDataContainer * m_dn;
};

class WidgetSplitDataOutDrawer : public BaseWidgetSplitDrawer, public core::DataListener  {
public:

    WidgetSplitDataOutDrawer(WidgetSplitterContainer * c, core::BaseDataLinkContainer* d)
    : m_container(c)
    , m_dn(d) {
        m_dn->addListener(this);
    }

    virtual ~WidgetSplitDataOutDrawer() {
        if (m_dn)
            m_dn->delListener(this);
    }

    void draw(float w,float h) {
        if (m_dn==NULL) return;

        auto data = m_dn->internalData().get<WidgetData>();
        if (data) data->draw(w,h);
        else {
            auto new_data = WidgetFactory::getFactory()->create(m_dn);
            m_dn->internalData().set<WidgetData>(new_data);
            new_data->draw(w,h);
        }
    }

    void notify_data(core::TaskEvent::UPtr& ) {}

    void notify_data_deleted(core::BaseDataContainer * ) {
        m_dn = NULL;
        m_container->deselectWidget();
    }

    const char * getName() override {
        return m_dn->getName().c_str();
    }

    const void * getVoid() const override { return m_dn; }

private:
    WidgetSplitterContainer * m_container;
	core::BaseDataLinkContainer * m_dn;
};

class WidgetSplitInternalTasks : public BaseWidgetSplitDrawer {
public:

	WidgetSplitInternalTasks(core::TaskNode* d) : m_task(d) {}

    void draw(float /*w*/,float /*h*/)
	{
		std::set<core::TaskNode::LocalTask::SPtr> tasks = m_task->getTasks();

		for(auto& task : tasks)
		{
			std::string taskName = task.getName();

            core::TaskEvent::UPtr tempEvent = core::TaskEvent::create();
			const bool taskValid = task->testRequirements(tempEvent,NULL);

			if(taskName.empty()) taskName = "Unnamed";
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
				for(auto& link : inputs->getInputs())
				{
                    ImGui::TextWrapped("- %s",link->getName().c_str());
				}
				ImGui::Unindent();

			}
			ImGui::Spacing();
			ImGui::TextWrapped("REQUIREMENTS :");
			for(auto& requirement : task->getRequirements())
			{
				const bool requirementmet = requirement->canExecute(task.get());
                ImGui::TextColored((requirementmet ?  ImColor(150,250,150) : ImColor(250,150,150)),"- %s",(requirement->getClassName() + " -> " + (requirementmet? "met" : "NOT MET !")).c_str());
				ImGui::Indent();
				for(auto& link : requirement->getConcernedLinks())
				{
                    ImGui::TextWrapped("- %s", link->getName().c_str());
				}
				ImGui::Unindent();

			}

			ImGui::Unindent();
			ImGui::Separator();

		}
    }

    const char * getName() override {
        return "InternalTasks";
    }

    const void * getVoid() const override { return m_task; }

private:
	core::TaskNode* m_task;
};

class WidgetSplitInfos : public BaseWidgetSplitDrawer {
public:

	WidgetSplitInfos(const std::stringstream * d) : m_ss(d) {}

    void draw(float /*w*/,float /*h*/)
	{
        ImGui::Text("%s", m_ss->str().c_str());
    }

    const char * getName() override {
        return "Infos";
    }

    const void * getVoid() const override { return m_ss; }

private:
	const std::stringstream* m_ss;
};

class WidgetSplitParamsDrawer : public BaseWidgetSplitDrawer, public core::DataListener {
public:

    WidgetSplitParamsDrawer(WidgetSplitterContainer * c,core::BaseParameter * d)
    : m_container(c)
    , m_params(d) {
        m_params->addListener(this);
    }

    virtual ~WidgetSplitParamsDrawer() {
        if (m_params)
            m_params->delListener(this);
    }

    void notify_data(core::TaskEvent::UPtr& ) {}

    void notify_data_deleted(core::BaseDataContainer * ) {
        m_params = NULL;
        m_container->deselectWidget();
    }

    void draw(float w,float h) {
        auto data = m_params->internalData().get<WidgetData>();

        if (data == NULL) {
            auto new_data = WidgetFactory::getFactory()->create(m_params);
            m_params->internalData().set<WidgetData>(new_data);
            data = new_data;
        }

        data->draw(w,h);
    }

    const char * getName() override {
        return m_params->getName().c_str();
    }

    const void * getVoid() const override { return m_params; }

private:
    WidgetSplitterContainer * m_container;
    core::BaseParameter * m_params;
};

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

}
