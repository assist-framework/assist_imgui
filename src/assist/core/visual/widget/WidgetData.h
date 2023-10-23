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

class WidgetData : public core::InternalDataContainer::InternalData {
public:

    virtual void draw(float w, float h) = 0;

    virtual unsigned getMinimumHeight() { return 0; }
};

template<class T>
class TWidgetData : public WidgetData {
public:
    typedef core::BaseTDataContainer<T> DATA;

    TWidgetData(typename DATA::WPtr p)
    : m_data(p) {}

    virtual void internal_draw(DATA * d,float, float) = 0;

    void draw(float w, float h) {
        auto d = m_data.lock();
        if (!d) return;
        internal_draw(d.get(),w,h);
    }


protected:
    typename DATA::WPtr m_data;
};

class GenericDataWidget : public WidgetData {
public:

    GenericDataWidget(core::BaseDataContainer::WPtr p)
    : m_data(p) {}

    void draw(float width, float height) override {
        auto data = m_data.lock();
        if (!data) return;

        m_buf.resize(data->getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),data->getValueString().c_str());

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CtrlEnterForNewLine | ImGuiInputTextFlags_NoHorizontalScroll;
        ImVec2 size(width,height);
        if (ImGui::InputTextMultiline(" ", m_buf.data(), m_buf.size(), size, input_text_flags)) {
            data->setValueString(m_buf.data());
		}
    }

private:
    core::BaseDataContainer::WPtr m_data;
    std::vector<char> m_buf;
};

class FilenameWidget : public TWidgetData<core::Filename> {
public:

    typedef TWidgetData<core::Filename> Inherit;
    typedef Inherit::DATA DATA;

    FilenameWidget(typename DATA::WPtr p)
    : Inherit(p) {}

    void internal_draw(DATA * data, float, float) override {
        m_buf.resize(data->getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),data->getValueString().c_str());

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
        if (ImGui::InputText(" ", m_buf.data(), m_buf.size(), input_text_flags)) {
            data->setValueString(m_buf.data());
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

            data->setValue(temp);
		}
	}

private:
    std::vector<char> m_buf;
	ImGui::FileBrowser m_openFileDialog;
};

template<class T>
class DataListOptionWidget : public TWidgetData<core::ListOption<T>> {
public:

    typedef TWidgetData<core::ListOption<T>> Inherit;
    typedef typename Inherit::DATA DATA;

    DataListOptionWidget(typename DATA::WPtr p)
    : Inherit(p) {}

    void internal_draw(DATA * data, float, float) override {

		static ImGuiComboFlags flags = 0;

		// Create the dropdown list
		// Using the generic BeginCombo() API, you have full control over how to display the combo contents.
		// (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
		// stored in the object itself, etc.)
		unsigned item_current_idx = 0; // Here we store our selection data as an index.
		bool hasSelected = false;
		std::stringstream ss;
        ss << (*(data->getValue().getVector()))[data->getValue().getSelectedIndex()];
		const char* combo_preview_value = ss.str().c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
		if (ImGui::BeginCombo(" ", combo_preview_value, flags))
		{
            for (unsigned n = 0; n < data->getValue().getVector()->size(); n++)
			{
				const bool is_selected = (item_current_idx == n);
				std::stringstream ss2;
                ss2 << (*(data->getValue().getVector()))[n];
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
        if(hasSelected && (data->getValue().getSelectedIndex() != item_current_idx))
		{
            data->beginEdit().setSelectedIndex(item_current_idx);
            data->endEdit();
		}
	}

};

class BooleanDataWidget : public TWidgetData<bool> {
public:

    typedef TWidgetData<bool> Inherit;
    typedef typename Inherit::DATA DATA;

    BooleanDataWidget(typename DATA::WPtr p)
    : Inherit(p) {}

    void internal_draw(DATA * data,float width, float height) override {

		float originalPosX = ImGui::GetCursorPosX();
		float originalPosy = ImGui::GetCursorPosY();
		ImGui::SetCursorPosX(originalPosX + (width - ImGui::GetFrameHeight())/2);
		if(height>0)
			ImGui::SetCursorPosY(originalPosy + (height - ImGui::GetFrameHeight())/2);

		ImGui::PushID(this);

        bool imBool = data->getValue();
        if (ImGui::Checkbox(" ",&imBool)) {
            data->setValue(imBool);
		}
		ImGui::PopID();
		ImGui::SetCursorPosX(originalPosX);
		if(height>0)
			ImGui::SetCursorPosY(originalPosy);


	}

};

template <int C, class T>
class RangeDataWidget : public TWidgetData<core::TRange<C,T> > {
public:
    typedef TWidgetData<core::TRange<C,T> > Inherit;
    typedef typename Inherit::DATA DATA;

    RangeDataWidget(typename DATA::WPtr p)
    : Inherit(p) {}

    void internal_draw(DATA * data, float width, float /*height*/) override {
		ImGui::PushItemWidth(width);
		for(unsigned i=0; i<C; ++i)
		{
            m_internalValues[i] = data->getValue()[i];
			if constexpr (std::is_same_v<T,float>)
                ImGui::SliderFloat(" ",&m_internalValues[i],data->getValue().min(),data->getValue().max());
			else if constexpr (std::is_same_v<T,int>)
                ImGui::SliderInt(" ",&m_internalValues[i],data->getValue().min(),data->getValue().max());
		}
		ImGui::PopItemWidth();

		bool modified = false;
		for(unsigned i=0; i<C; ++i)
		{
            if(abs(m_internalValues[i] - data->getValue()[i])>std::numeric_limits<T>::epsilon())
			{
                data->beginEdit().setVal(i,m_internalValues[i]);
				modified = true;
			}
		}
		if(modified)
            data->endEdit();
	}

private:
	fixed_array<T, C> m_internalValues;
};


template <int C, class T>
class VectorVecDataTextWidget : public TWidgetData<std::vector<core::Vec<C,T> > > {
public:
    typedef TWidgetData<std::vector<core::Vec<C,T> > > Inherit;
    typedef typename Inherit::DATA DATA;

    VectorVecDataTextWidget(typename DATA::WPtr p)
    : Inherit(p) {}

    void internal_draw(DATA * data, float /*width*/, float /*height*/) override {

        int width = ImGui::CalcTextSize("0.000000000").x;
        int x = ImGui::GetCursorPosX();
        int y = ImGui::GetCursorPosY();


        for (int j = 0; j < C; ++j) {
            ImGui::SetCursorPosY(y);
            for (unsigned i = 0; i < data->getValue().size(); ++i) {
                ImGui::SetCursorPosX(x + j*width);
                ImGui::Text("%f",(float) data->getValue()[i][j]);
            }

        }
    }
};

template <int C, class T>
class VectorVecDataWidget : public TWidgetData<std::vector<core::Vec<C,T> > > {
public:
    typedef TWidgetData<std::vector<core::Vec<C,T> > > Inherit;
    typedef typename Inherit::DATA DATA;

    VectorVecDataWidget(typename DATA::WPtr p)
    : Inherit(p)
	, m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
    , m_delIdMin(0) {}

    void internal_draw(DATA * data,float width, float height) override {

//        if (height < 0) //Draw real widget
//        {
//            ImGui::BeginChild("vectorChild", ImVec2(ImGui::GetContentRegionAvail().x,
//                                                    fmin(ImGui::GetContentRegionAvail().y,(data->beginEdit().size() + 2)*ImGui::GetTextLineHeightWithSpacing()*1.5)));


//			ImGui::Text("Input");
//			ImGui::SameLine();
//			ImGui::PushItemWidth(90);
//			ImGui::PushID(&m_nbElem);
//			ImGui::InputScalar("elems",ImGuiDataType_U32,&m_nbElem, NULL, NULL, "%u");
//			ImGui::PopID();
//			ImGui::SameLine();
//			ImGui::PopItemWidth();
//			ImGui::Text("in position");
//			ImGui::SameLine();
//			ImGui::PushItemWidth(90);
//			ImGui::PushID(&m_insertId);
//			ImGui::InputScalar("id",ImGuiDataType_U32,&m_insertId, NULL, NULL, "%u");
//			ImGui::PopID();
//			ImGui::PopItemWidth();

//			ImGui::SameLine();
//			if(ImGui::Button("ADD"))
//			{
//				std::vector<core::Vec<C,T> > temp;
//				temp.resize(m_nbElem);
//                m_insertId = std::min(m_insertId,(unsigned) data->beginEdit().size());
//                data->beginEdit().insert(std::next(data->beginEdit().begin(),m_insertId),temp.begin(),temp.end());
//                data->endEdit();
//			}

//			ImGui::Text("Delete elems from");
//			ImGui::SameLine();
//			ImGui::PushItemWidth(90);
//			ImGui::PushID(&m_delIdMin);
//			ImGui::InputScalar("id min",ImGuiDataType_U32,&m_delIdMin, NULL, NULL, "%u");
//			ImGui::PopID();
//			ImGui::SameLine();
//			ImGui::PopItemWidth();
//			ImGui::Text("to");
//			ImGui::SameLine();
//			ImGui::PushItemWidth(90);
//			ImGui::PushID(&m_delIdMax);
//			ImGui::InputScalar("id max (not included)",ImGuiDataType_U32,&m_delIdMax, NULL, NULL, "%u");
//			ImGui::PopID();
//			ImGui::PopItemWidth();

//			ImGui::SameLine();
//            if(ImGui::Button("DEL") && data->beginEdit().size())
//			{
//				m_delIdMin = std::max(m_delIdMin,(unsigned) 0);
//                m_delIdMax = std::min(m_delIdMax,(unsigned) data->beginEdit().size() );
//				m_delIdMax = std::max(m_delIdMax,m_delIdMin);
//                data->beginEdit().erase(std::next(data->beginEdit().begin(),m_delIdMin),std::next(data->beginEdit().begin(),m_delIdMax));
//                data->endEdit();
//			}

        int size = data->getValue().size();
        if (ImGui::InputInt("Size",&size)) {
            if (size<0) size=0;
            data->beginEdit().resize(size);
            data->endEdit();
        }

        const auto & vec_data = data->getValue();
        if (vec_data.empty()) return;
        if (width<5) return;
        if (height<5) return;

        ImGui::BeginTable((char*) this, C,
                          ImGuiTableFlags_SizingFixedSame |
                          ImGuiTableFlags_NoClip |
//                          ImGuiTableFlags_ScrollX |
                          ImGuiTableFlags_BordersInnerH |
                          ImGuiTableFlags_BordersOuterH |
                          ImGuiTableFlags_BordersInnerV |
                          ImGuiTableFlags_BordersOuterV,
                          ImVec2(width,height-15));
//            ImGui::TableHeadersRow();

        float column_width = (width-15)/C;
        if (column_width<5) return;

        for (unsigned i = 0; i < data->getValue().size(); ++i) {
            ImGui::TableNextRow();

            for (int j = 0; j < C; ++j) {
                ImGui::TableSetColumnIndex(j);

                ImGui::PushID(&vec_data[i][j]);
                ImGui::PushItemWidth(column_width);

                if(std::is_same_v<double,T>) {
                    double v = vec_data[i][j];
                    if (ImGui::InputDouble("##v", (double *) &v,0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue)) {
                        data->beginEdit()[i][j] = v;
                        data->endEdit();
                    }
                } else if(std::is_same_v<float,T>) {
                    float v = vec_data[i][j];
                    if(ImGui::InputFloat("##v", (float*)  &v,0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue)) {
                        data->beginEdit()[i][j] = v;
                        data->endEdit();
                    }
                } else if(std::is_same_v<int,T> ) {
                    int v = vec_data[i][j];
                    if(ImGui::InputInt("##v", (int*) &v,0,0,ImGuiInputTextFlags_EnterReturnsTrue)) {
                        data->beginEdit()[i][j] = v;
                        data->endEdit();
                    }
                } else if(std::is_same_v<unsigned,T> ) {
                    unsigned v = vec_data[i][j];
                    if(ImGui::InputScalar("##v", ImGuiDataType_U32, &v, NULL, NULL, "%u",ImGuiInputTextFlags_EnterReturnsTrue)) {
                        data->beginEdit()[i][j] = v;
                        data->endEdit();
                    }
                }

                ImGui::PopItemWidth();
                ImGui::PopID();
            }
        }

        ImGui::EndTable();
    }


private:
    std::vector<char> m_buf; // WARNING Overflow
	unsigned m_nbElem;
	unsigned m_insertId;
    unsigned m_delIdMax;
	unsigned m_delIdMin;
};

template <class T>
class VectorDataWidget : public TWidgetData<std::vector<T> > {
public:
    typedef TWidgetData<std::vector<T> > Inherit;
    typedef typename Inherit::DATA DATA;

    VectorDataWidget(typename DATA::WPtr p)
    : Inherit(p)
	, m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
	, m_delIdMin(0)
    {}

    void internal_draw(DATA * data,float /*width*/, float /*height*/) override
    {

//        if (height < 0) //Draw real widget
//        {
            ImGui::BeginChild("vectorChild", ImVec2(ImGui::GetContentRegionAvail().x,
                                                    fmin(ImGui::GetContentRegionAvail().y,(data->beginEdit().size() + 2)*ImGui::GetTextLineHeightWithSpacing()*1.5)));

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
                m_insertId = std::min(m_insertId,(unsigned) data->beginEdit().size());
                data->beginEdit().insert(std::next(data->beginEdit().begin(),m_insertId),temp.begin(),temp.end());
                data->endEdit();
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
            if(ImGui::Button("DEL") && data->beginEdit().size())
            {
                m_delIdMin = std::max(m_delIdMin,(unsigned) 0);
                m_delIdMax = std::min(m_delIdMax,(unsigned) data->beginEdit().size() );
                m_delIdMax = std::max(m_delIdMax,m_delIdMin);
                data->beginEdit().erase(std::next(data->beginEdit().begin(),m_delIdMin),std::next(data->beginEdit().begin(),m_delIdMax));
                data->endEdit();

            }





            ImGui::BeginTable((char*) this, 1,
                              ImGuiTableFlags_SizingFixedSame | ImGuiTableFlags_NoClip | ImGuiTableFlags_ScrollX |
                              ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_BordersOuterH |
                              ImGuiTableFlags_BordersInnerV | ImGuiTableFlags_BordersOuterV ,
                              ImVec2(ImGui::GetContentRegionAvail().x,
                                     ImGui::GetContentRegionAvail().y));
//            ImGui::TableHeadersRow();




            for (unsigned i = 0; i < data->getValue().size(); ++i)
            {
//                    ImGui::TableSetColumnWidth(i, 100);
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);

                ImGui::PushID(&(data->beginEdit()[i]));
                ImGui::PushItemWidth(98);

                if(std::is_same_v<double,T>)
                {
                    if (ImGui::InputDouble("##v", (double *) &(data->beginEdit()[i]),0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue))
                        data->endEdit();

                }
                else if(std::is_same_v<float,T>)
                {
                    if(ImGui::InputFloat("##v", (float*)  &(data->beginEdit()[i]),0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue))
                        data->endEdit();
                }
                else if(std::is_same_v<int,T> )
                {
                    if(ImGui::InputInt("##v", (int*) &(data->beginEdit()[i]),0,0,ImGuiInputTextFlags_EnterReturnsTrue))
                        data->endEdit();
                }
                else if(std::is_same_v<unsigned,T> )
                {
                    if(ImGui::InputScalar("##v", ImGuiDataType_U32, &(data->beginEdit()[i]), NULL, NULL, "%u",ImGuiInputTextFlags_EnterReturnsTrue))
                        data->endEdit();
                }

                ImGui::PopItemWidth();
                ImGui::PopID();

            }


            ImGui::EndTable();
            ImGui::EndChild();
//		}
//		else
//		{
//            m_buf.resize(data->getValueString().size()+BUFFER_REDRAW_SIZE);
//            strcpy(m_buf.data(),data->getValueString().c_str());

//            ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
//            if (ImGui::InputText(" ", m_buf.data(), m_buf.size(), input_text_flags)) {
//                data->setValueString(m_buf.data());
//			}
//		}

    }


private:
    std::vector<char> m_buf; // WARNING Overflow
	unsigned m_nbElem;
	unsigned m_insertId;
    unsigned m_delIdMax;
	unsigned m_delIdMin;

};

class DataRTSChedulerWidget : public TWidgetData<core::DataRTScheduler> {
public:
    typedef TWidgetData<core::DataRTScheduler> Inherit;
    typedef typename Inherit::DATA DATA;

    DataRTSChedulerWidget(typename DATA::WPtr d)
    : Inherit(d) {}

    void internal_draw(DATA * data, float /*width*/, float /*height*/) override {
//        ImGui::PushItemWidth(width);
//        ImGui::PushID(this);
        if(ImGui::Button("Update")) {
            data->beginEdit().update();
            data->endEdit();
        }
//        ImGui::PopID();
//        ImGui::PopItemWidth();
    }
};

}
