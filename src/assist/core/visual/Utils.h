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

namespace assist::visual {


#define MINIMUM_SPLITTER_WIDTH 1

class WindowGuiItem;

class GuiItem : public core::InternalDataContainer::InternalDataWithParams {
public:

    Params<std::string> p_window;

    GuiItem()
    : p_window(initParams(&p_window,"window","name of attached window"))
    , m_window(NULL){}

    virtual void draw_from_window() = 0;

    WindowGuiItem * getWindow() { return m_window; }

    void setWindow(WindowGuiItem * w);

private:
    WindowGuiItem * m_window;
};

class WindowGuiItem {
    friend class GuiItem;
public:

    virtual const std::string & getName() = 0;

    virtual void setName(const std::string & ) = 0;

    virtual double getFrequency() = 0;

    virtual void setFrequency(double f) = 0;

    const std::set<GuiItem*> & getCustomWindows() { return m_gui; }

protected:
    std::set<GuiItem*> m_gui;

private:
    void add_custom_gui(GuiItem* g) {
        m_gui.insert(g);
    }

    virtual void remove_custom_gui(GuiItem * g) {
        m_gui.erase(g);
    }
};

inline void GuiItem::setWindow(WindowGuiItem * w) {
    if (m_window)
        m_window->remove_custom_gui(this);

    if (w) {
        w->add_custom_gui(this);
        p_window.setValue(w->getName());
    } else {
        p_window.setValue("");
    }

    m_window = w;
}



static inline bool testCtrl_plus_Key(ImGuiKey imKey)
{
    static int s_state = 0;
    if( s_state == 0 )
    {
        if( ImGui::GetKeyPressedAmount(ImGuiKey_LeftCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_LeftCtrl)
            || ImGui::GetKeyPressedAmount(ImGuiKey_RightCtrl,1000,1) || ImGui::IsKeyDown(ImGuiKey_RightCtrl))
            s_state = 1;
    }
    if( s_state == 1 )
    {
        if(ImGui::GetKeyPressedAmount(imKey,1000,1))
            s_state = 2;
        else if(!ImGui::IsKeyDown(ImGuiKey_LeftCtrl) && !ImGui::IsKeyDown(ImGuiKey_RightCtrl))
            s_state = 0;
    }
    if( s_state == 2 )
    {
        s_state = 0;
        return true;
    }
    return false;
}

inline static bool comboSelection(const std::vector<std::string> & input, unsigned & preview, std::string comboText)
{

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

class BaseWidgetSplitDrawer {
public:
    typedef std::shared_ptr<BaseWidgetSplitDrawer> SPtr;

    virtual void draw(float w,float h) = 0;

    virtual const char * getName() = 0;

    virtual const void * getVoid() const = 0;

};

class WidgetSplitValueDrawer : public BaseWidgetSplitDrawer {
public:

    WidgetSplitValueDrawer(core::BaseDataContainer * d) : m_dn(d) {}

    void draw(float w,float h) {
        auto data = m_dn->internalData().get<WidgetData>();
        if (data) data->draw(w,h);
        else {
            auto new_data = WidgetFactory::getFactory()->create(m_dn);
            m_dn->internalData().set<WidgetData>(new_data);
            new_data->draw(w,h);
        }
    }

    const char * getName() override {
        return "Value";
    }

    const void * getVoid() const override { return m_dn; }


private:
    core::BaseDataContainer * m_dn;
};

class WidgetSplitDaraOutDrawer : public BaseWidgetSplitDrawer {
public:

    WidgetSplitDaraOutDrawer(core::BaseDataLinkContainer* d) : m_dn(d) {}

    void draw(float w,float h) {
        auto data = m_dn->internalData().get<WidgetData>();
        if (data) data->draw(w,h);
        else {
            auto new_data = WidgetFactory::getFactory()->create(m_dn);
            m_dn->internalData().set<WidgetData>(new_data);
            new_data->draw(w,h);
        }
    }

    const char * getName() override {
        return m_dn->getName().c_str();
    }

    const void * getVoid() const override { return m_dn; }

private:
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
			ImGui::TextWrapped(taskName.c_str());

			ImGui::Indent();

			ImGui::Spacing();
			ImGui::TextWrapped("INPUTS :");
			for(auto& inputs : task->getInputs())
			{
				ImGui::TextWrapped(("- " + inputs->getClassName()).c_str());
				ImGui::Indent();
				for(auto& link : inputs->getInputs())
				{
					ImGui::TextWrapped(("- " + link->getName()).c_str());
				}
				ImGui::Unindent();

			}
			ImGui::Spacing();
			ImGui::TextWrapped("REQUIREMENTS :");
			for(auto& requirement : task->getRequirements())
			{
				const bool requirementmet = requirement->canExecute(task.get());
				ImGui::TextColored((requirementmet ?  ImColor(150,250,150) : ImColor(250,150,150)),("- " + requirement->getClassName() + " -> " + (requirementmet? "met" : "NOT MET !")).c_str());
				ImGui::Indent();
				for(auto& link : requirement->getConcernedLinks())
				{
					ImGui::TextWrapped(("- " + link->getName()).c_str());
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
		ImGui::Text(m_ss->str().c_str());
    }

    const char * getName() override {
        return "Infos";
    }

    const void * getVoid() const override { return m_ss; }

private:
	const std::stringstream* m_ss;
};

class WidgetSplitParamsDrawer : public BaseWidgetSplitDrawer {
public:

    WidgetSplitParamsDrawer(core::BaseParameter * d) : m_params(d) {}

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
