#pragma once

#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <assist/visual/imgui.h>
#include <assist/core/model/Base.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/components/RTScheduler.h>
#include <imfilebrowser.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::visual {

#define BUFFER_REDRAW_SIZE 50

class BaseWidget : public core::InternalData {
public:
    typedef std::shared_ptr<BaseWidget> SPtr;

    inline void draw() {
        draw_widget(ImGui::GetContentRegionAvail().x,
                    ImGui::GetContentRegionAvail().y);
    }

private:
    virtual void draw(float w, float h) = 0;

    virtual void update_widget() {}

    virtual unsigned getMinimumHeight() { return 0; }

    inline void draw_widget(float w = 0, float h = 0) {
        update_widget();
        draw(w,h);
    }
};


class EmptyWidget : public BaseWidget {
public:

    EmptyWidget(core::InternalDataOwner * o)
    : m_type(&typeid(*o)) {}

    void draw(float /*w*/, float /*h*/) override {
        ImGui::Text("No widget for type %s",core::helper::NameDecoder::decodeFullClassName(*m_type).c_str());
    }

    const std::type_info * m_type;
};

template<class T>
class TBaseWidget : public BaseWidget {
public:

    typedef T DATA_WIDGET;

    TBaseWidget(core::Base * d) {
        m_data = dynamic_cast<T*>(d);
    }

    T * getThis() { return m_data; }

protected:
    T * m_data;
};

template<class T>
class TBaseWidgetData : public BaseWidget {
public:

    typedef T DATA_WIDGET;

    TBaseWidgetData(core::ConnectableData<T> * d)
    : m_data(d) {}

    virtual void update() {}

    void update_widget() override {
        if (m_last_modif != m_data->getNbModification()) {
            m_last_modif = m_data->getNbModification();
            update();
        }
    }

    inline const T * getValue() {
//        const T * ptr = core::helper::AbiCast::abi_dynamic_cast<T>(m_data->getValueVoid(),m_data->getTypeInfo());
//        return ptr;
        return &m_data->getValue();
    }

    inline T * beginEdit() {
//        T * ptr = core::helper::AbiCast::abi_dynamic_cast<T>(m_data->beginEditVoid(),m_data->getTypeInfo());
//        return ptr;
        return &m_data->beginEdit();
    }

    void endEdit() {
        return m_data->endEdit();
    }

    inline void setValue(const T & v) {
//        T * ptr = core::helper::AbiCast::abi_dynamic_cast<T>(m_data->beginEditVoid(),m_data->getTypeInfo());
//        if (ptr) (*ptr) = v;
//        m_data->endEdit();
        m_data->setValue(v);
    }

    std::string getValueString() {
        return m_data->getValueString();
    }

    void setValueString(const char * str) {
        return m_data->setValueString(str);
    }

    std::string getPathName() const {
        return m_data->getName();
    }

protected:
    core::ConnectableData<T> * m_data;
    long m_last_modif;
};

class GenericDataWidget : public BaseWidget {
public:

    GenericDataWidget(core::BaseData * d)
    : m_data(d) {}

    unsigned getNbLines() {
        unsigned res = 0;
        for (unsigned i=0;i<m_buf.size();i++) {
            if (m_buf[i] == '\n') res++;
        }
        return res+1;
    }

    std::string getPathName() const {
        return m_data->getName();
    }

    void draw(float width, float height) override {
        m_buf.resize(m_data->getValueString().size()+BUFFER_REDRAW_SIZE);
        strcpy(m_buf.data(),m_data->getValueString().c_str());

        float h = (ImGui::GetTextLineHeightWithSpacing()+5) * getNbLines();
        if (height > 0 && h>height) h = height;

        ImGuiInputTextFlags input_text_flags = ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_CtrlEnterForNewLine | ImGuiInputTextFlags_NoHorizontalScroll;
        ImVec2 size(width,h);
        if (ImGui::InputTextMultiline("##GenericDataWidget", m_buf.data(), m_buf.size(), size, input_text_flags)) {
            m_data->setValueString(m_buf.data());
        }
    }

private:
    std::vector<char> m_buf;
    core::BaseData * m_data;
};

class FilenameWidget : public TBaseWidgetData<core::Filename> {
public:

    FilenameWidget(core::ConnectableData<core::Filename> * d)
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

    DataListOptionWidget(core::ConnectableData<core::ListOption<T>> * d)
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

    BooleanDataWidget(core::ConnectableData<bool> * d)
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

        bool imBool = (bool) *data;
        if (ImGui::Checkbox("##BoolValue",&imBool)) {
            if (imBool) setValue(true);
            else setValue(false);
		}
		ImGui::PopID();
//		ImGui::SetCursorPosX(originalPosX);
//		if(height>0)
//			ImGui::SetCursorPosY(originalPosy);
	}

};

class QuatDataWidget : public TBaseWidgetData<Quat> {
public:

    QuatDataWidget(core::ConnectableData<Quat> * d)
    : TBaseWidgetData(d) {}

    void draw(float /*width*/, float /*height*/) override {
        const Quat * data = getValue();
        if (!data) return;


        auto sz_quat = ImGui::GetContentRegionAvail().x/4.0;
        auto sz_euler = ImGui::GetContentRegionAvail().x/3.0;

        ImGui::PushID(this);

        double qx = (*data)[0];
        double qy = (*data)[1];
        double qz = (*data)[2];
        double qw = (*data)[3];
        auto euler = data->toEulerVector();
        euler[0] *= 180/M_PI;
        euler[1] *= 180/M_PI;
        euler[2] *= 180/M_PI;

        ImGui::PushItemWidth(sz_quat);
        ImGui::Text("Quat:");ImGui::SameLine();
        if (ImGui::InputDouble("##qx",&qx)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(q);
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##qy",&qy)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(q);
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##qz",&qz)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(q);
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##qw",&qw)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(q);
        }
        ImGui::PopItemWidth();

        ImGui::PushItemWidth(sz_euler);
        ImGui::Text("Euler Angles:");ImGui::SameLine();
        if (ImGui::InputDouble("##rx",&euler[0],ImGuiInputTextFlags_EnterReturnsTrue)) {
            double rad_x = euler[0] * M_PI / 180.0;
            double rad_y = euler[1] * M_PI / 180.0;
            double rad_z = euler[2] * M_PI / 180.0;
            setValue(Quat::fromEuler(rad_x,rad_y,rad_z));
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##ry",&euler[1],ImGuiInputTextFlags_EnterReturnsTrue)) {
            double rad_x = euler[0] * M_PI / 180.0;
            double rad_y = euler[1] * M_PI / 180.0;
            double rad_z = euler[2] * M_PI / 180.0;
            setValue(Quat::fromEuler(rad_x,rad_y,rad_z));
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##rz",&euler[2],ImGuiInputTextFlags_EnterReturnsTrue)) {
            double rad_x = euler[0] * M_PI / 180.0;
            double rad_y = euler[1] * M_PI / 180.0;
            double rad_z = euler[2] * M_PI / 180.0;
            setValue(Quat::fromEuler(rad_x,rad_y,rad_z));
        }
        ImGui::PopItemWidth();
        ImGui::PopID();
    }
};

class RigidDataWidget : public TBaseWidgetData<Rigid3d> {
public:

    RigidDataWidget(core::ConnectableData<Rigid3d> * d)
    : TBaseWidgetData(d) {}

    void draw(float /*width*/, float /*height*/) override {
        const Rigid3d * data = getValue();
        if (!data) return;


        auto sz_quat = ImGui::GetContentRegionAvail().x/4.0;
        auto sz_euler = ImGui::GetContentRegionAvail().x/3.0;

        ImGui::PushID(this);

        auto center = data->getCenter();
        double qx = data->getOrientation()[0];
        double qy = data->getOrientation()[1];
        double qz = data->getOrientation()[2];
        double qw = data->getOrientation()[3];
        auto euler = data->getOrientation().toEulerVector();
        euler[0] *= 180/M_PI;
        euler[1] *= 180/M_PI;
        euler[2] *= 180/M_PI;

        ImGui::PushItemWidth(sz_euler);
        ImGui::Text("Center:");ImGui::SameLine();
        if (ImGui::InputDouble("##x",&center[0],0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            setValue(Rigid3d(center,Quat(qx,qy,qz,qw)));
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##y",&center[1],0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            setValue(Rigid3d(center,Quat(qx,qy,qz,qw)));
        }
        ImGui::SameLine();
        ImGui::PushItemWidth(-FLT_MIN);
        if (ImGui::InputDouble("##z",&center[2],0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            setValue(Rigid3d(center,Quat(qx,qy,qz,qw)));
        }

        ImGui::PushItemWidth(sz_quat);
        ImGui::Text("Quat:");ImGui::SameLine();
        if (ImGui::InputDouble("##qx",&qx,0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(Rigid3d(center,q));
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##qy",&qy,0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(Rigid3d(center,q));
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##qz",&qz,0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(Rigid3d(center,q));
        }
        ImGui::SameLine();
        ImGui::PushItemWidth(-FLT_MIN);
        if (ImGui::InputDouble("##qw",&qw,0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            Quat q(qx,qy,qz,qw);
            q.normalize();
            setValue(Rigid3d(center,q));
        }
        ImGui::PopItemWidth();

        ImGui::PushItemWidth(sz_euler);
        ImGui::Text("Euler Angles:");ImGui::SameLine();
        if (ImGui::InputDouble("##rx",&euler[0],0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            double rad_x = euler[0] * M_PI / 180.0;
            double rad_y = euler[1] * M_PI / 180.0;
            double rad_z = euler[2] * M_PI / 180.0;
            setValue(Rigid3d(center,Quat::fromEuler(rad_x,rad_y,rad_z)));
        }
        ImGui::SameLine();
        if (ImGui::InputDouble("##ry",&euler[1],0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            double rad_x = euler[0] * M_PI / 180.0;
            double rad_y = euler[1] * M_PI / 180.0;
            double rad_z = euler[2] * M_PI / 180.0;
            setValue(Rigid3d(center,Quat::fromEuler(rad_x,rad_y,rad_z)));
        }
        ImGui::SameLine();
        ImGui::PushItemWidth(-FLT_MIN);
        if (ImGui::InputDouble("##rz",&euler[2],0.1, 1.0, "%.3f",ImGuiInputTextFlags_EnterReturnsTrue)) {
            double rad_x = euler[0] * M_PI / 180.0;
            double rad_y = euler[1] * M_PI / 180.0;
            double rad_z = euler[2] * M_PI / 180.0;
            setValue(Rigid3d(center,Quat::fromEuler(rad_x,rad_y,rad_z)));
        }
        ImGui::PopItemWidth();
        ImGui::PopID();
    }
};


template <int C, class T>
class RangeDataWidget : public TBaseWidgetData<core::TRange<C,T>> {
public:

    RangeDataWidget(core::ConnectableData<core::TRange<C,T>> * d)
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

    VectorVecDataTextWidget(core::ConnectableData<std::vector<core::Vec<C,T> >> * d)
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

    VectorVecDataWidget(core::ConnectableData<std::vector<core::Vec<C,T> >> * d)
    : TBaseWidgetData<std::vector<core::Vec<C,T> > >(d)
    , m_nbElem(0)
	, m_insertId(0)
	, m_delIdMax(0)
    , m_delIdMin(0) {}

    void draw(float /*width*/, float /*height*/) override {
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
//        if (width<5) return;
//        if (height<5) return;

//        float column_width = (ImGui::GetContentRegionAvail().x-15)/C;
//        if (column_width<10) return;

        if (ImGui::BeginTable((char*) this, C,
                          ImGuiTableFlags_SizingStretchSame |
                          ImGuiTableFlags_NoClip |
//                          ImGuiTableFlags_ScrollX |
                          ImGuiTableFlags_BordersInnerH |
                          ImGuiTableFlags_BordersOuterH |
                          ImGuiTableFlags_BordersInnerV |
                          ImGuiTableFlags_BordersOuterV)) {
            for (unsigned i = 0; i < data->size(); ++i) {
                ImGui::TableNextRow();

                for (int j = 0; j < C; ++j) {
                    ImGui::TableSetColumnIndex(j);

                    ImGui::PushID(&vec_data[i][j]);
//                    ImGui::PushItemWidth(column_width);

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

//                    ImGui::PopItemWidth();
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

    VectorDataWidget(core::Base * d)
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
//            ImGui::BeginChild("vectorChild", ImVec2(ImGui::GetContentRegionAvail().x,
//                                                    fmin(ImGui::GetContentRegionAvail().y,(data->beginEdit().size() + 2)*ImGui::GetTextLineHeightWithSpacing()*1.5)));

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
//            ImGui::EndChild();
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
