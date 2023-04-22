#pragma once

#include <assist/core/helper/NameDecoder.h>
#include <assist/core/visual/Utils.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/visual/widget/WidgetFactory.h>


namespace assist::visual
{
using namespace visual;


class BaseCustomGUI : public GuiItem
{
public :
	typedef std::shared_ptr<BaseCustomGUI> SPtr;

	core::Params<std::string> d_name;

	BaseCustomGUI()
	: d_name(initParams(&d_name, "name", "name"))
	{}

	virtual ~BaseCustomGUI() = default;

    virtual const std::string & getName() const override final { return d_name.getValue(); }
	virtual std::string getClassName() const final { return core::helper::NameDecoder::decodeClassName(typeid(*this));	}

	virtual void parametrize()
	{
		for (auto it = getParams().cbegin(); it != getParams().cend(); it++)
		{
			auto params = *it;

			if (ImGui::TreeNode(params->getName().c_str()))
			{
				auto data = params->internalData().get<visual::WidgetData>();

				if (data == NULL)
				{
					auto new_data = WidgetFactory::getFactory()->create(params);
					params->internalData().set<WidgetData>(new_data);
					data = new_data;
				}

				data->draw(ImGui::GetWindowContentRegionWidth(), -1);

				ImGui::TreePop();
			}
		}
			if(getParams().empty())
				ImGui::TextWrapped("No parameter available");

	}

    virtual void drawInternal(FlowView * fw) final {
		ImGui::BeginChild(getName().c_str(), ImVec2(0, 0),true );
        draw(fw);
		ImGui::EndChild();
    }


    virtual void draw(FlowView * /*fw*/=NULL ) {}

    virtual void nodesDuplicated(FlowView* /*fw*/,
                                 std::unordered_map<core::TaskNode*,core::TaskNode*> /*taskParentChildMap*/,
                                 std::unordered_map<core::BaseDataNode*,core::BaseDataNode*> /*dataParentChildMap*/) {}

	virtual void newObjectCreated(FlowView* /*fw*/, core::BaseNode* /*node*/) {}

private:
};

}
