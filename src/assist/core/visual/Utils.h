#pragma once

#include <memory>
#include <vector>
#include <functional>
#include <memory>
#include <list>

#include <assist/core/Context.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/type/vector.h>
#include <assist/core/visual/widget/WidgetFactory.h>

namespace assist::visual {

class FlowView;

class GuiItem : public core::InternalDataContainer::InternalDataWithParams {
public:

	virtual void draw(FlowView *) = 0;

};


class TemporaryPopUp
{
public:
	TemporaryPopUp(std::function<bool()> drawFunc, std::string name) : m_drawFunction(drawFunc), m_name(name), m_draw(true) {}
	~TemporaryPopUp() = default;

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

private:
	std::function<bool()> m_drawFunction;
	std::string m_name;
	bool m_draw;
};

class BaseWidgetSplitDrawer {
public:
    typedef std::shared_ptr<BaseWidgetSplitDrawer> SPtr;

    virtual void draw(float w,float h) = 0;

    virtual const char * getName() = 0;

    virtual void * getVoid() = 0;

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

    void * getVoid() override { return m_dn; }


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

    void * getVoid() override { return m_dn; }

private:
    core::BaseDataLinkContainer* m_dn;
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

    void * getVoid() override { return m_params; }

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
