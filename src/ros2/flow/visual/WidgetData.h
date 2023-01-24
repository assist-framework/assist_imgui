#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <map>
#include <set>
#include <memory>
#include <imgui.h>
#include <ros2/flow/model/Base.h>
#include <ros2/flow/type/FileName.h>
#include <ros2/flow/type/DataListOption.h>

namespace ros2::flow::visual {

class WidgetData : public flow::InternalDataContainer::InternalData {
public:
    virtual void draw(float, float) = 0;

    std::string getInternalDataName() { return "WidgetData"; }
};

//template<class DATA, class WIDGET>
//class GenericDataWidget : public WidgetData {
//public:

//    GenericDataWidget(DATA * p) : m_parameter(p) {}

//    void draw() {
//        WIDGET::draw(m_parameter);
//    }

//private:
//    DATA * m_parameter;
//};

class GenericDataWidget : public WidgetData {
public:

    GenericDataWidget(BaseDataContainer * p) : m_data(p), buf(NULL) {}

    void draw(float width, float height) override {

		int inputSize = std::max(500,(int) (m_data->getValueString().size())*2);
		if(!buf) delete buf;
		buf = new char[inputSize];
		strcpy(buf,m_data->getValueString().c_str());



		float originalPosy = ImGui::GetCursorPosY();
		if(height>0)
			ImGui::SetCursorPosY(originalPosy + (height - ImGui::GetFontSize())/2 - 3);

		ImGui::PushItemWidth(width);
		ImGui::PushID(this);
		ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
		if (ImGui::InputText(" ", buf, inputSize, input_text_flags)) {
			m_data->setValueString(buf);
		}
		ImGui::PopID();
		ImGui::PopItemWidth();

		if(height>0)
			ImGui::SetCursorPosY(originalPosy);

//        if (ImGui::InputText("Input", InputBuf, IM_ARRAYSIZE(InputBuf), input_text_flags, &TextEditCallbackStub, (void*)this))
//        {
//            char* s = InputBuf;
//            Strtrim(s);
//            if (s[0])
//                ExecCommand(s);
//            strcpy(s, "");
//            reclaim_focus = true;
//        }
    }

private:
	char * buf; // WARNING Overflow

	BaseDataContainer * m_data;
};

template<class T>
class StringDataWidget : public WidgetData {
public:

    StringDataWidget(BaseTDataContainer<T> * p) : m_data(p) {}

//    static int TextEditCallbackStub(ImGuiInputTextCallbackData* data)
//    {
//        std::cout << "CALLBACK" << std::endl;
////        ExampleAppConsole* console = (ExampleAppConsole*)data->UserData;
////        return console->TextEditCallback(data);
//        return 0;
//    }

    void draw(float, float) override {
//        ImGui::Text("Value (string) : %s", m_parameter->getValue().c_str());

		int inputSize = std::max(500,(int) (m_data->getValueString().size())*2);
		if(!buf) delete buf;
		buf = new char[inputSize];
		strcpy(buf,m_data->getValueString().c_str());

		ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
        if (ImGui::InputText(" ", buf, inputSize, input_text_flags)) {
            m_data->setValueString(buf);
        }

//        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_EscapeClearsAll | ImGuiInputTextFlags_CallbackCompletion | ImGuiInputTextFlags_CallbackHistory;
//        if (ImGui::InputText("Input", buf, IM_ARRAYSIZE(buf), input_text_flags, &TextEditCallbackStub, (void*)this)) {
//            std::cout << "HOHO" << std::endl;
//        }
//            ;
//)
//        {
//            char* s = InputBuf;
//            Strtrim(s);
//            if (s[0])
//                ExecCommand(s);
//            strcpy(s, "");
//            reclaim_focus = true;
//        }
    }

private:
    char * buf; // WARNING Overflow
    BaseTDataContainer<T> * m_data;
};

template<class T>
class DataListOptionWidget : public WidgetData {
public:

	DataListOptionWidget(BaseTDataContainer<ListOption<T>> * p) : m_data(p) {}

//    static int TextEditCallbackStub(ImGuiInputTextCallbackData* data)
//    {
//        std::cout << "CALLBACK" << std::endl;
////        ExampleAppConsole* console = (ExampleAppConsole*)data->UserData;
////        return console->TextEditCallback(data);
//        return 0;
//    }

	void draw(float, float) override {

		static ImGuiComboFlags flags = 0;

		// Create the dropdown list
		// Using the generic BeginCombo() API, you have full control over how to display the combo contents.
		// (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
		// stored in the object itself, etc.)
		unsigned item_current_idx = 0; // Here we store our selection data as an index.
		bool hasSelected = false;
		const char* combo_preview_value = m_data->getValue().getVector()->operator[](m_data->getValue().getSelectedIndex()).c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
		if (ImGui::BeginCombo(" ", combo_preview_value, flags))
		{
			for (unsigned n = 0; n < m_data->getValue().getVector()->size(); n++)
			{
				const bool is_selected = (item_current_idx == n);
				if (ImGui::Selectable(m_data->getValue().getVector()->operator[](n).c_str(), is_selected))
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
		if(hasSelected && (m_data->getValue().getSelectedIndex() != item_current_idx))
		{
			m_data->beginEdit().setSelectedIndex(item_current_idx);
			m_data->endEdit();
		}
	}

private:
	BaseTDataContainer<ListOption<T>> * m_data;
};


class BooleanDataWidget : public WidgetData {
public:

	BooleanDataWidget(BaseDataContainer * p)
	{
		m_data = dynamic_cast<BaseTDataContainer<bool> *>(p);
	};

	void draw(float width, float height) override {

		float originalPosX = ImGui::GetCursorPosX();
		float originalPosy = ImGui::GetCursorPosY();
		ImGui::SetCursorPosX(originalPosX + (width - ImGui::GetFrameHeight())/2);
		if(height>0)
			ImGui::SetCursorPosY(originalPosy + (height - ImGui::GetFrameHeight())/2);

		ImGui::PushID(this);
		if(!m_data) return;
		m_imBool = m_data->getValue();
		if (ImGui::Checkbox(" ",&m_imBool)) {
			m_data->setValue(m_imBool);
		}
		ImGui::PopID();
		ImGui::SetCursorPosX(originalPosX);
		if(height>0)
			ImGui::SetCursorPosY(originalPosy);


	}

private:
	bool m_imBool;
	BaseTDataContainer<bool> * m_data;
};

}
