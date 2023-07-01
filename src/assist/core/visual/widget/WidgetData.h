#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <map>
#include <set>
#include <memory>
#include <assist/core/visual/imgui.h>
#include <assist/core/model/Base.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/components/RTScheduler.h>
#include <imfilebrowser.h>


namespace assist::visual {

#define BUFFER_REDRAW_SIZE 50

class WidgetData : public core::InternalDataContainer::InternalData, public core::DataListener {
public:
    WidgetData(core::BaseDataContainer * p) : m_valid(true) {
        p->addListener(this);
    }

    void draw(float w, float h) {
        if (m_valid)
            internal_draw(w,h);
    }

    void notify_data(core::TaskEvent::UPtr& ) {}

    void notify_data_deleted(core::BaseDataContainer * d) {
        d->delListener(this);
    }

    virtual void internal_draw(float, float) = 0;

    virtual unsigned getMinimumHeight() { return 0; }

protected:
    bool m_valid;
};

class GenericDataWidget : public WidgetData {
public:

    GenericDataWidget(core::BaseDataContainer * p)
    : WidgetData(p)
    , m_data(p) {}

    void internal_draw(float width, float height) override {
        m_buf.resize(m_data->getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),m_data->getValueString().c_str());

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CtrlEnterForNewLine | ImGuiInputTextFlags_NoHorizontalScroll;
        ImVec2 size(width,height);
        if (ImGui::InputTextMultiline(" ", m_buf.data(), m_buf.size(), size, input_text_flags)) {
            m_data->setValueString(m_buf.data());
		}
    }

private:
	core::BaseDataContainer * m_data;
    std::vector<char> m_buf;
};

class FilenameWidget : public WidgetData {
public:

    FilenameWidget(core::BaseTDataContainer<core::Filename> * p)
    : WidgetData(p)
    , m_data(p) {}

    void internal_draw(float, float) override {
        m_buf.resize(m_data->getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),m_data->getValueString().c_str());

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
        if (ImGui::InputText(" ", m_buf.data(), m_buf.size(), input_text_flags)) {
            m_data->setValueString(m_buf.data());
		}
		ImGui::SameLine();
        if(ImGui::Button("Open")) {
            const std::string open_dir = assist::core::helper::FileRepository::getParentDirectory(assist::core::helper::FileRepository::getScenePath());
            m_openFileDialog.SetPwd(open_dir.c_str());
			m_openFileDialog.SetTitle("Open file");
			if(!m_openFileDialog.IsOpened())
				m_openFileDialog.Open();
		}

		m_openFileDialog.Display();

		if(m_openFileDialog.HasSelected())
		{
			std::string temp = m_openFileDialog.GetSelected().string();
			m_openFileDialog.ClearSelected();
			m_openFileDialog.Close();

			m_data->setValue(temp);

		}
	}

private:
    std::vector<char> m_buf;
	core::BaseTDataContainer<core::Filename> * m_data;
	ImGui::FileBrowser m_openFileDialog;

};

template<class T>
class DataListOptionWidget : public WidgetData {
public:

    DataListOptionWidget(core::BaseTDataContainer<core::ListOption<T>> * p)
    : WidgetData(p)
    , m_data(p) {}

    void internal_draw(float, float) override {

		static ImGuiComboFlags flags = 0;

		// Create the dropdown list
		// Using the generic BeginCombo() API, you have full control over how to display the combo contents.
		// (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
		// stored in the object itself, etc.)
		unsigned item_current_idx = 0; // Here we store our selection data as an index.
		bool hasSelected = false;
		std::stringstream ss;
		ss << (*(m_data->getValue().getVector()))[m_data->getValue().getSelectedIndex()];
		const char* combo_preview_value = ss.str().c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
		if (ImGui::BeginCombo(" ", combo_preview_value, flags))
		{
			for (unsigned n = 0; n < m_data->getValue().getVector()->size(); n++)
			{
				const bool is_selected = (item_current_idx == n);
				std::stringstream ss2;
				ss2 << (*(m_data->getValue().getVector()))[n];
				if (ImGui::Selectable(ss2.str().c_str(), is_selected))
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
	core::BaseTDataContainer<core::ListOption<T>> * m_data;
};

class BooleanDataWidget : public WidgetData {
public:

    BooleanDataWidget(core::BaseTDataContainer<bool> * p)
    : WidgetData(p)
    , m_data(p) {
        m_imBool = m_data->getValue();
    }

    void internal_draw(float width, float height) override {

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
	core::BaseTDataContainer<bool> * m_data;
};

template <int C, class T>
class RangeDataWidget : public WidgetData {
public:

    RangeDataWidget(core::BaseTDataContainer< core::TRange<C,T> > * p)
    : WidgetData(p)
    , m_data(p) {}

    void internal_draw(float width, float /*height*/) override {
		ImGui::PushItemWidth(width);
		for(unsigned i=0; i<C; ++i)
		{
			m_internalValues[i] = m_data->getValue()[i];
			if constexpr (std::is_same_v<T,float>)
				ImGui::SliderFloat(" ",&m_internalValues[i],m_data->getValue().min(),m_data->getValue().max());
			else if constexpr (std::is_same_v<T,int>)
				ImGui::SliderInt(" ",&m_internalValues[i],m_data->getValue().min(),m_data->getValue().max());
		}
		ImGui::PopItemWidth();

		bool modified = false;
		for(unsigned i=0; i<C; ++i)
		{
			if(abs(m_internalValues[i] - m_data->getValue()[i])>std::numeric_limits<T>::epsilon())
			{
				m_data->beginEdit().setVal(i,m_internalValues[i]);
				modified = true;
			}
		}
		if(modified)
			m_data->endEdit();
	}

private:
	core::BaseTDataContainer< core::TRange<C,T> > * m_data;
	fixed_array<T, C> m_internalValues;
};


template <int C, class T>
class VectorVecDataTextWidget : public WidgetData {
public:

    VectorVecDataTextWidget(core::BaseTDataContainer< std::vector<core::Vec<C,T> > > * p)
    : WidgetData(p)
    , m_data(p) {}

    void internal_draw(float /*width*/, float /*height*/) override {

        int width = ImGui::CalcTextSize("0.000000000").x;
        int x = ImGui::GetCursorPosX();
        int y = ImGui::GetCursorPosY();


        for (int j = 0; j < C; ++j) {
            ImGui::SetCursorPosY(y);
            for (unsigned i = 0; i < m_data->getValue().size(); ++i) {
                ImGui::SetCursorPosX(x + j*width);
                ImGui::Text("%f",(float) m_data->getValue()[i][j]);
            }

        }
    }

private:
    core::BaseTDataContainer< std::vector<core::Vec<C,T> > > * m_data;
};

template <int C, class T>
class VectorVecDataWidget : public WidgetData {
public:

    VectorVecDataWidget(core::BaseTDataContainer< std::vector<core::Vec<C,T> > > * p)
    : WidgetData(p)
	, m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
	, m_delIdMin(0)
    , m_data(p) {}

    void internal_draw(float /*width*/, float /*height*/) override {

//        if (height < 0) //Draw real widget
//        {
            ImGui::BeginChild("vectorChild", ImVec2(ImGui::GetContentRegionAvail().x,
													fmin(ImGui::GetContentRegionAvail().y,(m_data->beginEdit().size() + 2)*ImGui::GetTextLineHeightWithSpacing()*1.5)));


			ImGui::Text("Input");
			ImGui::SameLine();
			ImGui::PushItemWidth(90);
			ImGui::PushID(&m_nbElem);
			ImGui::InputScalar("elems",ImGuiDataType_U32,&m_nbElem, NULL, NULL, "%u");
			ImGui::PopID();
			ImGui::SameLine();
			ImGui::PopItemWidth();
			ImGui::Text("in position");
			ImGui::SameLine();
			ImGui::PushItemWidth(90);
			ImGui::PushID(&m_insertId);
			ImGui::InputScalar("id",ImGuiDataType_U32,&m_insertId, NULL, NULL, "%u");
			ImGui::PopID();
			ImGui::PopItemWidth();

			ImGui::SameLine();
			if(ImGui::Button("ADD"))
			{
				std::vector<core::Vec<C,T> > temp;
				temp.resize(m_nbElem);
				m_insertId = std::min(m_insertId,(unsigned) m_data->beginEdit().size());
				m_data->beginEdit().insert(std::next(m_data->beginEdit().begin(),m_insertId),temp.begin(),temp.end());
				m_data->endEdit();
			}

			ImGui::Text("Delete elems from");
			ImGui::SameLine();
			ImGui::PushItemWidth(90);
			ImGui::PushID(&m_delIdMin);
			ImGui::InputScalar("id min",ImGuiDataType_U32,&m_delIdMin, NULL, NULL, "%u");
			ImGui::PopID();
			ImGui::SameLine();
			ImGui::PopItemWidth();
			ImGui::Text("to");
			ImGui::SameLine();
			ImGui::PushItemWidth(90);
			ImGui::PushID(&m_delIdMax);
			ImGui::InputScalar("id max (not included)",ImGuiDataType_U32,&m_delIdMax, NULL, NULL, "%u");
			ImGui::PopID();
			ImGui::PopItemWidth();

			ImGui::SameLine();
			if(ImGui::Button("DEL") && m_data->beginEdit().size())
			{
				m_delIdMin = std::max(m_delIdMin,(unsigned) 0);
				m_delIdMax = std::min(m_delIdMax,(unsigned) m_data->beginEdit().size() );
				m_delIdMax = std::max(m_delIdMax,m_delIdMin);
				m_data->beginEdit().erase(std::next(m_data->beginEdit().begin(),m_delIdMin),std::next(m_data->beginEdit().begin(),m_delIdMax));
				m_data->endEdit();
			}




			ImGui::BeginTable((char*) this, C,
                              ImGuiTableFlags_SizingFixedSame | ImGuiTableFlags_NoClip | ImGuiTableFlags_ScrollX |
                              ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_BordersOuterH |
                              ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_BordersOuterV,
                              ImVec2(ImGui::GetContentRegionAvail().x,
									 ImGui::GetContentRegionAvail().y));
//            ImGui::TableHeadersRow();

            ImGui::TableNextRow();


            for (unsigned i = 0; i < m_data->getValue().size(); ++i)
			{
				for (int j = 0; j < C; ++j)
				{
                    ImGui::TableSetColumnIndex(j);
//                    ImGui::TableSetColumnWidth(i, 100);

                    ImGui::PushID(&(m_data->beginEdit()[i][j]));
                    ImGui::PushItemWidth(98);
                    if(std::is_same_v<double,T>)
					{
						if (ImGui::InputDouble("##v", (double *) &(m_data->beginEdit()[i][j]),0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue))
							m_data->endEdit();
					}
					else if(std::is_same_v<float,T>)
					{
						if(ImGui::InputFloat("##v", (float*)  &(m_data->beginEdit()[i][j]),0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue))
							m_data->endEdit();
					}
                    else if(std::is_same_v<int,T> )
					{
						if(ImGui::InputInt("##v", (int*) &(m_data->beginEdit()[i][j]),0,0,ImGuiInputTextFlags_EnterReturnsTrue))
							m_data->endEdit();
					}
					else if(std::is_same_v<unsigned,T> )
					{
						if(ImGui::InputScalar("##v", ImGuiDataType_U32, &(m_data->beginEdit()[i][j]), NULL, NULL, "%u",ImGuiInputTextFlags_EnterReturnsTrue))
							m_data->endEdit();
					}

                    ImGui::PopItemWidth();
                    ImGui::PopID();
                }
                if (i != (m_data->getValue().size() - 1))
                {
                    ImGui::TableNextRow();
                }
            }
            ImGui::EndTable();
			ImGui::EndChild();
//        } else {
//            m_buf.resize(m_data->getValueString().size()+BUFFER_REDRAW_SIZE);
//            strcpy(m_buf.data(),m_data->getValueString().c_str());

//            ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
//            if (ImGui::InputText(" ", m_buf.data(), m_buf.size(), input_text_flags)) {
//                m_data->setValueString(m_buf.data());
//            }
//        }
    }


private:
    std::vector<char> m_buf; // WARNING Overflow
	unsigned m_nbElem;
	unsigned m_insertId;
    unsigned m_delIdMax;
	unsigned m_delIdMin;
    core::BaseTDataContainer< std::vector<core::Vec<C,T> > > * m_data;

};

template <class T>
class VectorDataWidget : public WidgetData
{
public:

	VectorDataWidget(core::BaseDataContainer * p)
    : WidgetData(p)
	, m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
	, m_delIdMin(0)
	{
		m_data = dynamic_cast<core::BaseTDataContainer< std::vector<T> > *>(p);
    }

    void internal_draw(float /*width*/, float /*height*/) override
    {

//        if (height < 0) //Draw real widget
//        {
            ImGui::BeginChild("vectorChild", ImVec2(ImGui::GetContentRegionAvail().x,
                                                    fmin(ImGui::GetContentRegionAvail().y,(m_data->beginEdit().size() + 2)*ImGui::GetTextLineHeightWithSpacing()*1.5)));

            ImGui::Text("Input");
            ImGui::SameLine();
            ImGui::PushItemWidth(90);
            ImGui::PushID(&m_nbElem);
            ImGui::InputScalar("elems",ImGuiDataType_U32,&m_nbElem, NULL, NULL, "%u");
            ImGui::PopID();
            ImGui::SameLine();
            ImGui::PopItemWidth();
            ImGui::Text("in position");
            ImGui::SameLine();
            ImGui::PushItemWidth(90);
            ImGui::PushID(&m_insertId);
            ImGui::InputScalar("id",ImGuiDataType_U32,&m_insertId, NULL, NULL, "%u");
            ImGui::PopID();
            ImGui::PopItemWidth();

            ImGui::SameLine();
            if(ImGui::Button("ADD"))
            {
                std::vector<T > temp;
                temp.resize(m_nbElem);
                m_insertId = std::min(m_insertId,(unsigned) m_data->beginEdit().size());
                m_data->beginEdit().insert(std::next(m_data->beginEdit().begin(),m_insertId),temp.begin(),temp.end());
                m_data->endEdit();
            }

            ImGui::Text("Delete elems from");
            ImGui::SameLine();
            ImGui::PushItemWidth(90);
            ImGui::PushID(&m_delIdMin);
            ImGui::InputScalar("id min",ImGuiDataType_U32,&m_delIdMin, NULL, NULL, "%u");
            ImGui::PopID();
            ImGui::SameLine();
            ImGui::PopItemWidth();
            ImGui::Text("to");
            ImGui::SameLine();
            ImGui::PushItemWidth(90);
            ImGui::PushID(&m_delIdMax);
            ImGui::InputScalar("id max (not included)",ImGuiDataType_U32,&m_delIdMax, NULL, NULL, "%u");
            ImGui::PopID();
            ImGui::PopItemWidth();

            ImGui::SameLine();
            if(ImGui::Button("DEL") && m_data->beginEdit().size())
            {
                m_delIdMin = std::max(m_delIdMin,(unsigned) 0);
                m_delIdMax = std::min(m_delIdMax,(unsigned) m_data->beginEdit().size() );
                m_delIdMax = std::max(m_delIdMax,m_delIdMin);
                m_data->beginEdit().erase(std::next(m_data->beginEdit().begin(),m_delIdMin),std::next(m_data->beginEdit().begin(),m_delIdMax));
                m_data->endEdit();

            }





            ImGui::BeginTable((char*) this, 1,
                              ImGuiTableFlags_SizingFixedSame | ImGuiTableFlags_NoClip | ImGuiTableFlags_ScrollX |
                              ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_BordersOuterH |
                              ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_BordersOuterV ,
                              ImVec2(ImGui::GetContentRegionAvail().x,
                                     ImGui::GetContentRegionAvail().y));
//            ImGui::TableHeadersRow();




            for (unsigned i = 0; i < m_data->getValue().size(); ++i)
            {
//                    ImGui::TableSetColumnWidth(i, 100);
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);

                ImGui::PushID(&(m_data->beginEdit()[i]));
                ImGui::PushItemWidth(98);

                if(std::is_same_v<double,T>)
                {
                    if (ImGui::InputDouble("##v", (double *) &(m_data->beginEdit()[i]),0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue))
                        m_data->endEdit();

                }
                else if(std::is_same_v<float,T>)
                {
                    if(ImGui::InputFloat("##v", (float*)  &(m_data->beginEdit()[i]),0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue))
                        m_data->endEdit();
                }
                else if(std::is_same_v<int,T> )
                {
                    if(ImGui::InputInt("##v", (int*) &(m_data->beginEdit()[i]),0,0,ImGuiInputTextFlags_EnterReturnsTrue))
                        m_data->endEdit();
                }
                else if(std::is_same_v<unsigned,T> )
                {
                    if(ImGui::InputScalar("##v", ImGuiDataType_U32, &(m_data->beginEdit()[i]), NULL, NULL, "%u",ImGuiInputTextFlags_EnterReturnsTrue))
                        m_data->endEdit();
                }

                ImGui::PopItemWidth();
                ImGui::PopID();

            }


            ImGui::EndTable();
            ImGui::EndChild();
//		}
//		else
//		{
//            m_buf.resize(m_data->getValueString().size()+BUFFER_REDRAW_SIZE);
//            strcpy(m_buf.data(),m_data->getValueString().c_str());

//            ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
//            if (ImGui::InputText(" ", m_buf.data(), m_buf.size(), input_text_flags)) {
//                m_data->setValueString(m_buf.data());
//			}
//		}

    }


private:
    std::vector<char> m_buf; // WARNING Overflow
	unsigned m_nbElem;
	unsigned m_insertId;
    unsigned m_delIdMax;
	unsigned m_delIdMin;
    core::BaseTDataContainer< std::vector<T> > * m_data;


};



class DataRTSChedulerWidget : public WidgetData
{
public:

    DataRTSChedulerWidget(core::BaseTDataContainer<core::DataRTScheduler> * d)
    : WidgetData(d)
    , m_data(d) {}

    void internal_draw(float /*width*/, float /*height*/) override {
//        ImGui::PushItemWidth(width);
//        ImGui::PushID(this);
        if(ImGui::Button("Update")) {
            m_data->beginEdit().update();
            m_data->endEdit();
        }
//        ImGui::PopID();
//        ImGui::PopItemWidth();
    }

private:
    core::BaseTDataContainer<core::DataRTScheduler> * m_data;
};

}
