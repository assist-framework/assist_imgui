#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>


namespace assist::visual {

using namespace visual;


class BaseCustomGUI : public GuiItem
{
public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

    virtual void setDefaultName() {
        m_name = getClassName() + std::to_string((size_t) this);
    }

    virtual const std::string & getName() const override final { return m_name; }

	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

    void parametrize() {
//        m_parametrize = true;
        //        if (m_parametrize)  {
        //            if (ImGui::Begin("Parametrize",&m_parametrize)) {
        //                for (auto it = getParams().cbegin(); it != getParams().cend(); it++)
        //                {
        //                    auto params = *it;

        //                    if (ImGui::TreeNode(params->getName().c_str()))
        //                    {
        //                        auto data = params->internalData().get<visual::WidgetData>();

        //                        if (data == NULL)
        //                        {
        //                            auto new_data = WidgetFactory::getFactory()->create(params);
        //                            params->internalData().set<WidgetData>(new_data);
        //                            data = new_data;
        //                        }

        //                        data->draw(ImGui::GetWindowContentRegionWidth(), -1);

        //                        ImGui::TreePop();
        //                    }
        //                }

        //                if(getParams().empty())
        //                    ImGui::TextWrapped("No parameter available");

        //                ImGui::End();
        //            }
        //        }
    }

    virtual void draw_from_window() final {
		ImGui::BeginChild(getName().c_str(), ImVec2(0, 0),true );
        draw();
        ImGui::EndChild();
    }

    virtual void nodesDuplicated(std::unordered_map<core::TaskNode*,core::TaskNode*> /*taskParentChildMap*/,
                                 std::unordered_map<core::BaseDataNode*,core::BaseDataNode*> /*dataParentChildMap*/) {}

    virtual void newObjectCreated(core::BaseNode* /*node*/) {}

private:
//    bool m_parametrize;

    virtual void draw() = 0;
};

}
