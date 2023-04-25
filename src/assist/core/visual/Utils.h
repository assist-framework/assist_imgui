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

namespace assist::visual {


//namespace ed = ax::NodeEditor;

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
}
