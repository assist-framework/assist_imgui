#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <typeinfo>
#include <map>
#include <set>
#include <memory>
#include <assist/visual/imgui.h>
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

class BaseWidget : public core::InternalDataContainer::InternalData {
public:

    typedef std::shared_ptr<BaseWidget> SPtr;

    virtual bool isValid() = 0;

    virtual unsigned getMinimumHeight() { return 0; }

    inline void draw_widget(float w, float h) {
        update_widget();
        draw(w,h);
    }

protected:
    virtual void draw(float w, float h) = 0;

    virtual void update_widget() {}
};

template<class T>
class TBaseWidget : public BaseWidget {
public:
    TBaseWidget(core::Base::SPtr d) {
        m_data = std::dynamic_pointer_cast<T>(d);
//        m_caster = assist::core::helper::CanCast::create(d->getTypeInfo());
    }

    bool isValid() final { return m_data.lock() != NULL; }

    T * getThis() {
        auto d = m_data.lock();
        if (!d) return NULL;
        return d.get();
//        T * ptr = NULL;
//        m_caster->doCast(typeid(T),(void**) &ptr,(const void*) d.get());
//        return ptr;
    }

protected:
    std::weak_ptr<T> m_data;
//    assist::core::helper::CanCast::UPtr m_caster;
};

template<class T>
class TBaseWidgetData : public BaseWidget {
public:

    TBaseWidgetData(core::Base::SPtr d) {
        m_data = std::dynamic_pointer_cast<core::BaseDataContainer>(d);
        m_caster = assist::core::helper::CanCast::create(d->getTypeInfo());

    }

    virtual void update() {}

    void update_widget() override {
        core::BaseDataContainer::SPtr data = m_data.lock();
        if (m_last_modif != data->getNumberOfModification()) {
            m_last_modif = data->getNumberOfModification();
            update();
        }
    }

    inline const T * getValue() {
        auto d = m_data.lock();
        if (!d) return NULL;
        T * ptr = NULL;
        m_caster->doCast(typeid(T),(void**) &ptr,(const void*) d->getValueVoid());
        return ptr;
    }

    inline T * beginEdit() {
        auto d = m_data.lock();
        if (!d) return NULL;
        T * ptr = NULL;
        m_caster->doCast(typeid(T),(void**) &ptr,(const void*) d->beginEditVoid());
        return ptr;
    }

    void endEdit() {
        auto d = m_data.lock();
        if (d) return d->endEdit();
    }

    inline void setValue(const T & v) {
        auto d = m_data.lock();
        if (!d) return;

        T * ptr = NULL;
        m_caster->doCast(typeid(T),(void**) &ptr,(const void*) d->beginEditVoid());
        (*ptr) = v;
        d->endEdit();
    }

    std::string getValueString() {
        auto d = m_data.lock();
        if (d) return d->getValueString();
        return "";
    }

    void setValueString(const char * str) {
        auto d = m_data.lock();
        if (d) return d->setValueString(str);
    }

    std::string getPathName() const {
        auto d = m_data.lock();
        if (d) return d->getName();
        return "Error name";
    }

    bool isValid() final { return m_data.lock() != NULL; }

protected:
    core::BaseDataContainer::WPtr m_data;
    assist::core::helper::CanCast::UPtr m_caster;
    long m_last_modif;

};

class GenericDataWidget : public BaseWidget {
public:

    GenericDataWidget(core::Base::SPtr d) {
        m_data = std::dynamic_pointer_cast<core::BaseDataContainer>(d);
    }

    unsigned getNbLines() {
        unsigned res = 0;
        for (unsigned i=0;i<m_buf.size();i++) {
            if (m_buf[i] == '\n') res++;
        }
        return res+1;
    }

    bool isValid() { return m_data.lock() != NULL; }

    std::string getPathName() const {
        auto d = m_data.lock();
        if (d) return d->getName();
        return "Error name";
    }

    void draw(float width, float height) override {
        auto data = m_data.lock();
        if (!data) return;

        m_buf.resize(data->getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),data->getValueString().c_str());

        float h = (ImGui::GetTextLineHeightWithSpacing()+5) * getNbLines();
        if (height > 0 && h>height) h = height;

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CtrlEnterForNewLine | ImGuiInputTextFlags_NoHorizontalScroll;
        ImVec2 size(width,h);
        if (ImGui::InputTextMultiline("##GenericDataWidget", m_buf.data(), m_buf.size(), size, input_text_flags)) {
            data->setValueString(m_buf.data());
        }
    }

private:
    std::vector<char> m_buf;
    core::BaseDataContainer::WPtr m_data;
};

class FilenameWidget : public TBaseWidgetData<core::Filename> {
public:

    FilenameWidget(core::Base::SPtr d)
    : TBaseWidgetData(d) {}

    void draw(float, float) override {
        const core::Filename * data = getValue();
        if (!data) return;

        m_buf.resize(getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),data->getFullPath().c_str());

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue;
        if (ImGui::InputText(" ", m_buf.data(), m_buf.size(), input_text_flags)) {
            setValueString(m_buf.data());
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

            setValueString(temp.c_str());
		}
	}

private:
    std::vector<char> m_buf;
	ImGui::FileBrowser m_openFileDialog;
};

template<class T>
class DataListOptionWidget : public TBaseWidgetData<core::ListOption<T>> {
public:

    DataListOptionWidget(core::Base::SPtr d)
    : TBaseWidgetData<core::ListOption<T>>(d) {}

    void draw(float, float) override {
        const core::ListOption<T> * data = this->getValue();
        if (!data) return;

        ImGuiComboFlags flags = 0;

		// Create the dropdown list
		// Using the generic BeginCombo() API, you have full control over how to display the combo contents.
		// (your selection data could be an index, a pointer to the object, an id for the object, a flag intrusively
		// stored in the object itself, etc.)
		unsigned item_current_idx = 0; // Here we store our selection data as an index.
		bool hasSelected = false;
		std::stringstream ss;
        ss << (*(data->getVector()))[data->getSelectedIndex()];
		const char* combo_preview_value = ss.str().c_str();  // Pass in the preview value visible before opening the combo (it could be anything)
        if (ImGui::BeginCombo(" ", combo_preview_value, flags))
		{
            for (unsigned n = 0; n < data->getVector()->size(); n++)
			{
				const bool is_selected = (item_current_idx == n);
				std::stringstream ss2;
                ss2 << (*(data->getVector()))[n];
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
        if(hasSelected && (data->getSelectedIndex() != item_current_idx))
		{
            this->beginEdit()->setSelectedIndex(item_current_idx);
            this->endEdit();
		}
	}

};

class BooleanDataWidget : public TBaseWidgetData<bool> {
public:

    BooleanDataWidget(core::Base::SPtr d)
    : TBaseWidgetData(d) {}

    void draw(float /*width*/, float /*height*/) override {
        const bool * data = getValue();
        if (!data) return;

//		float originalPosX = ImGui::GetCursorPosX();
//		float originalPosy = ImGui::GetCursorPosY();
//		ImGui::SetCursorPosX(originalPosX + (width - ImGui::GetFrameHeight())/2);
//		if(height>0)
//			ImGui::SetCursorPosY(originalPosy + (height - ImGui::GetFrameHeight())/2);

		ImGui::PushID(this);

        bool imBool = *data;
        if (ImGui::Checkbox("##BoolValue",&imBool)) {
            setValue(imBool);
		}
		ImGui::PopID();
//		ImGui::SetCursorPosX(originalPosX);
//		if(height>0)
//			ImGui::SetCursorPosY(originalPosy);
	}

};

template <int C, class T>
class RangeDataWidget : public TBaseWidgetData<core::TRange<C,T>> {
public:

    RangeDataWidget(core::Base::SPtr d)
    : TBaseWidgetData<core::TRange<C,T>>(d) {}

    void draw(float width, float /*height*/) override {
        const core::TRange<C,T> * data = this->getValue();
        if (!data) return;

        ImGui::PushItemWidth(width);
		for(unsigned i=0; i<C; ++i)
		{
            m_internalValues[i] = (*data)[i];
			if constexpr (std::is_same_v<T,float>)
                ImGui::SliderFloat(" ",&m_internalValues[i],data->min(),data->max());
			else if constexpr (std::is_same_v<T,int>)
                ImGui::SliderInt(" ",&m_internalValues[i],data->min(),data->max());
		}
		ImGui::PopItemWidth();

		for(unsigned i=0; i<C; ++i)
		{
            if(abs(m_internalValues[i] - (*data)[i])>std::numeric_limits<T>::epsilon())
			{
                this->beginEdit()->setVal(i,m_internalValues[i]);
                this->endEdit();
			}
		}
	}

private:
	fixed_array<T, C> m_internalValues;
};

template <int C, class T>
class VectorVecDataTextWidget : public TBaseWidgetData<std::vector<core::Vec<C,T> >> {
public:

    VectorVecDataTextWidget(core::Base::SPtr d)
    : TBaseWidgetData<std::vector<core::Vec<C,T> >>(d) {}

    void draw(float /*width*/, float /*height*/) override {
        const std::vector<core::Vec<C,T> > * data = this->getValue();
        if (!data) return;

        int width = ImGui::CalcTextSize("0.000000000").x;
        int x = ImGui::GetCursorPosX();
        int y = ImGui::GetCursorPosY();

        for (int j = 0; j < C; ++j) {
            ImGui::SetCursorPosY(y);
            for (unsigned i = 0; i < data->size(); ++i) {
                ImGui::SetCursorPosX(x + j*width);
                ImGui::Text("%f",(float) (*data)[i][j]);
            }

        }
    }
};

template <int C, class T>
class VectorVecDataWidget : public TBaseWidgetData<std::vector<core::Vec<C,T> > > {
public:

    VectorVecDataWidget(core::Base::SPtr d)
    : TBaseWidgetData<std::vector<core::Vec<C,T> > >(d)
    , m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
    , m_delIdMin(0) {}

    void draw(float width, float height) override {
        const std::vector<core::Vec<C,T> > * data = this->getValue();
        if (!data) return;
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

        int size = data->size();
        if (ImGui::InputInt("Size",&size)) {
            if (size<0) size=0;

            if (auto d = this->beginEdit()) {
                d->resize(size);
                this->endEdit();
            }
        }

        const auto & vec_data = (*data);
        if (vec_data.empty()) return;
        if (width<5) return;
        if (height<5) return;

        float column_width = (width-15)/C;
        if (column_width<10) return;

        bool ret = ImGui::BeginTable((char*) this, C,
                          ImGuiTableFlags_SizingFixedSame |
                          ImGuiTableFlags_NoClip |
//                          ImGuiTableFlags_ScrollX |
                          ImGuiTableFlags_BordersInnerH |
                          ImGuiTableFlags_BordersOuterH |
                          ImGuiTableFlags_BordersInnerV |
                          ImGuiTableFlags_BordersOuterV,
                          ImVec2(width,height-15));
        if (ret){
            for (unsigned i = 0; i < data->size(); ++i) {
                ImGui::TableNextRow();

                for (int j = 0; j < C; ++j) {
                    ImGui::TableSetColumnIndex(j);

                    ImGui::PushID(&vec_data[i][j]);
                    ImGui::PushItemWidth(column_width);

                    if(std::is_same_v<double,T>) {
                        double v = vec_data[i][j];
                        if (ImGui::InputDouble("##v", (double *) &v,0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue)) {
                            if (auto d = this->beginEdit()) {
                                (*d)[i][j] = v;
                                this->endEdit();
                            }
                        }
                    } else if(std::is_same_v<float,T>) {
                        float v = vec_data[i][j];
                        if(ImGui::InputFloat("##v", (float*)  &v,0.0,0.0,"%.6f",ImGuiInputTextFlags_EnterReturnsTrue)) {
                            if (auto d = this->beginEdit()) {
                                (*d)[i][j] = v;
                                this->endEdit();
                            }
                        }
                    } else if(std::is_same_v<int,T> ) {
                        int v = vec_data[i][j];
                        if(ImGui::InputInt("##v", (int*) &v,0,0,ImGuiInputTextFlags_EnterReturnsTrue)) {
                            if (auto d = this->beginEdit()) {
                                (*d)[i][j] = v;
                                this->endEdit();
                            }
                        }
                    } else if(std::is_same_v<unsigned,T> ) {
                        unsigned v = vec_data[i][j];
                        if(ImGui::InputScalar("##v", ImGuiDataType_U32, &v, NULL, NULL, "%u",ImGuiInputTextFlags_EnterReturnsTrue)) {
                            if (auto d = this->beginEdit()) {
                                (*d)[i][j] = v;
                                this->endEdit();
                            }
                        }
                    }

                    ImGui::PopItemWidth();
                    ImGui::PopID();
                }
            }

            ImGui::EndTable();
        }
    }


private:
    std::vector<char> m_buf; // WARNING Overflow
	unsigned m_nbElem;
	unsigned m_insertId;
    unsigned m_delIdMax;
	unsigned m_delIdMin;
};

template <class T>
class VectorDataWidget : public TBaseWidgetData<std::vector<T> > {
public:

    VectorDataWidget(core::Base::SPtr d)
    : TBaseWidgetData<std::vector<T> >(d)
	, m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
	, m_delIdMin(0)
    {}

    bool draw(float /*width*/, float /*height*/) override {
        const std::vector<T> * data = this->getValue();
        if (!data) return false;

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

        return true;

    }


private:
    std::vector<char> m_buf; // WARNING Overflow
	unsigned m_nbElem;
	unsigned m_insertId;
    unsigned m_delIdMax;
	unsigned m_delIdMin;

};

}
