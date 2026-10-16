#pragma once

#include <cmath> // M_PI enabled globally on MSVC via _USE_MATH_DEFINES
#include <string>
#include <stdio.h>
#include <stdlib.h>
#include <sstream>
#include <assist/visual/imgui.h>
#include <assist/core/model/Base.h>
#include <assist/core/model/Context.h>
#include <assist/core/model/InternalData.h>
#include <assist/core/model/links/DataOut.h>
#include <assist/core/model/links/Signals.h>
#include <assist/core/type/FileName.h>
#include <assist/core/type/Vec.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/type/RangeData.h>
#include <imfilebrowser.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::visual {

// The generic GUI reports user actions, not persistence details.
// assist_ast_imgui installs a concrete notifier in root InternalData.
class UserDataEditNotifier : public core::InternalData {
public:
    virtual void dataEdited(core::BaseData* data) = 0;
};
inline void notify_user_data_edit(core::BaseData* data) {
    if (!data) return;
    auto* root = core::RootContext::getRootContext();
    auto* notifier = root ? root->internalData().get<UserDataEditNotifier>() : nullptr;
    if (notifier) notifier->dataEdited(data);
}
#define BUFFER_REDRAW_SIZE 50

class BaseWidget : public core::InternalData {
public:
    typedef std::shared_ptr<BaseWidget> SPtr;

    inline void draw() {
        draw_widget(ImGui::GetContentRegionAvail().x,
                    ImGui::GetContentRegionAvail().y);
    }

    // Hosts with an explicit layout rectangle (notably the node editor) must
    // be able to pass that logical region directly.  Falling back to
    // GetContentRegionAvail() inside the widget makes the widget size depend on
    // the current ImGui window/zoom and can feed screen-space measurements back
    // into persistent node geometry.
    inline void drawInRegion(float width, float height) {
        draw_widget(width, height);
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

    EmptyWidget(core::Base * o)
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

    TBaseWidgetData(core::Base * d)
    : m_data(dynamic_cast<core::BaseData*>(d)) {}

    virtual void update() {}

    void update_widget() override {
        if (m_last_modif != m_data->getNbModification()) {
            m_last_modif = m_data->getNbModification();
            update();
        }
    }

    inline const T * getValue() {
        const T * ptr = core::helper::AbiCast::abi_dynamic_cast<T>(m_data->getValueVoid(),m_data->getDataTypeInfo());
        return ptr;
//        return &m_data->getValue();
    }

    inline T * beginEdit() {
        T * ptr = core::helper::AbiCast::abi_dynamic_cast<T>(m_data->beginEditVoid(),m_data->getDataTypeInfo());
        return ptr;
//        return &m_data->beginEdit();
    }

    void endEdit() {
        m_data->endEdit();
        notify_user_data_edit(m_data);
    }

    template<class U = T, std::enable_if_t<std::is_copy_assignable<U>::value, int> = 0>
    inline void setValue(const T & v) {
        T * ptr = core::helper::AbiCast::abi_dynamic_cast<T>(m_data->beginEditVoid(),m_data->getDataTypeInfo());
        if (ptr) (*ptr) = v;
        m_data->endEdit();
        notify_user_data_edit(m_data);
//        m_data->setValue(v);
    }

    std::string getValueString() {
        return m_data->getValueString();
    }

    void setValueString(const char * str) {
        m_data->setValueString(str);
        notify_user_data_edit(m_data);
    }

    std::string getPathName() const {
        return m_data->getName();
    }

protected:
    core::BaseData * m_data;
    long m_last_modif;
};

class GenericDataWidget : public BaseWidget {
public:

    GenericDataWidget(core::Base * d)
        : m_data(dynamic_cast<core::BaseData*>(d)) {}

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
            notify_user_data_edit(m_data);
        }
    }

private:
    std::vector<char> m_buf;
    core::BaseData * m_data;
};

class FilenameWidget : public TBaseWidgetData<core::Filename> {
public:

    FilenameWidget(core::Base * d)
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

    DataListOptionWidget(core::Base * d)
    : TBaseWidgetData<core::ListOption<T>>(d) {}

    void draw(float, float) override {
        const core::ListOption<T> * data = this->getValue();
        if (!data) return;

        ImGuiComboFlags flags = 0;

		// Create the dropdown list
		// Using the generic BeginCombo() API, you have full control over how to display the combo contents.
		// (your selection data could be an index, a pointer to the object, an id of the object, a flag intrusively
		// stored in the object itself, etc.)
		unsigned item_current_idx = 0; // Here we store our selection data as an index.
		bool hasSelected = false;
        if (ImGui::BeginCombo(" ", data->toString().c_str(), flags))
		{
            for (unsigned n = 0; n < data->getVector().size(); n++)
			{
				const bool is_selected = (item_current_idx == n);
				std::stringstream ss2;
                ss2 << data->getVector()[n];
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

    BooleanDataWidget(core::Base * d)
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

    QuatDataWidget(core::Base* d)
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

    RigidDataWidget(core::Base * d)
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

    RangeDataWidget(core::Base * d)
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

template <typename Container, typename ValueType, size_t N = 1>
class VectorDataWidgetTemplate : public TBaseWidgetData<Container> {
public:
    VectorDataWidgetTemplate(core::Base* d)
        : TBaseWidgetData<Container>(d)
        , m_nbElem(0)
        , m_insertId(0)
        , m_delIdMin(0)
        , m_delIdMax(0)
    {}

    void draw(float width, float height) override
    {
        const Container* data = this->getValue();
        if (!data) return;

        ImGui::PushID(this);

        //---------------------------------
        // TABLE DISPLAY
        //---------------------------------
        size_t columnCount = 1 + N; // Index + N values

        float rowHeight = ImGui::GetTextLineHeightWithSpacing();
        int rowCount = std::max(2,(int) data->size());// au moins 1-2 lignes visibles
        float visibleRows = std::min(20,rowCount) * rowHeight;//max 20 lignes visibles
        float minHeight = height - rowHeight * 2;//let button visible
        float tableHeight = std::max(visibleRows, minHeight);

        ImVec2 tableSize(width,tableHeight);

        float id_size = 0.1 * width;
        float w = (width - id_size) * 1.0 / N;

        if (ImGui::BeginTable("vector_table", (int)columnCount,
                              ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY | ImGuiTableFlags_RowBg,
                              tableSize))
        {
            // Setup columns
            ImGui::TableSetupColumn("Index", ImGuiTableColumnFlags_WidthFixed, id_size);
            for (size_t c = 0; c < N; ++c)
            {
                char colName[16];
                snprintf(colName, sizeof(colName), "V%zu", c);
                ImGui::TableSetupColumn(colName, ImGuiTableColumnFlags_WidthFixed, w);
            }

            // Use clipper for large vectors
            ImGuiListClipper clipper;
            clipper.Begin(data->size());

            while (clipper.Step())
            {
                for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i)
                {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%d", i);

                    ValueType* ptr = (ValueType*) &(*data)[i];

                    for (size_t j = 0; j < N; ++j)
                    {
                        ImGui::TableSetColumnIndex((int)(1 + j));
                        ImGui::PushID(int(i * N + j));
                        ImGui::SetNextItemWidth(-FLT_MIN); // stretch to column

                        ValueType* val = ptr + j;
                        bool changed = false;

                        if constexpr (std::is_same_v<ValueType, double>)
                            changed = ImGui::InputDouble("##v", val, 0, 0, "%.6f", ImGuiInputTextFlags_EnterReturnsTrue);
                        else if constexpr (std::is_same_v<ValueType, float>)
                            changed = ImGui::InputFloat("##v", val, 0, 0, "%.6f", ImGuiInputTextFlags_EnterReturnsTrue);
                        else if constexpr (std::is_same_v<ValueType, int>)
                            changed = ImGui::InputInt("##v", val, 0, 0, ImGuiInputTextFlags_EnterReturnsTrue);
                        else if constexpr (std::is_same_v<ValueType, unsigned>)
                            changed = ImGui::InputScalar("##v", ImGuiDataType_U32, val, nullptr, nullptr, "%u", ImGuiInputTextFlags_EnterReturnsTrue);

                        if (changed)
                        {
                            ValueType* buffer = (ValueType*) &(*this->beginEdit())[i];
                            buffer[j] = *val;
                            this->endEdit();
                        }

                        ImGui::PopID();
                    }
                }
            }

            ImGui::EndTable();
        }

        // Ligne finale pour le bouton "+/-"
        if (ImGui::Button("+/-##popup"))
            ImGui::OpenPopup("EditVectorPopup");

        if (ImGui::BeginPopup("EditVectorPopup"))
        {
            ImGui::Text("Add elements:");
            ImGui::PushItemWidth(60.0f);
            ImGui::InputScalar("##numAdd", ImGuiDataType_U32, &m_nbElem, nullptr, nullptr, "%u");
            ImGui::PopItemWidth();
            ImGui::SameLine();
            ImGui::Text("at index:");
            ImGui::SameLine();
            ImGui::PushItemWidth(60.0f);
            ImGui::InputScalar("##insertId", ImGuiDataType_U32, &m_insertId, nullptr, nullptr, "%u");
            ImGui::PopItemWidth();
            ImGui::SameLine();
            if (ImGui::Button("Add"))
            {
                auto buffer = this->beginEdit();
                m_insertId = std::min(m_insertId, (unsigned)buffer->size());
                buffer->insert(buffer->begin() + m_insertId, m_nbElem, typename Container::value_type{});
                this->endEdit();
            }

            ImGui::Separator();

            ImGui::Text("Remove elements:");
            ImGui::PushItemWidth(60.0f);
            ImGui::InputScalar("##delMin", ImGuiDataType_U32, &m_delIdMin, nullptr, nullptr, "%u");
            ImGui::PopItemWidth();
            ImGui::SameLine();
            ImGui::Text("to");
            ImGui::SameLine();
            ImGui::PushItemWidth(60.0f);
            ImGui::InputScalar("##delMax", ImGuiDataType_U32, &m_delIdMax, nullptr, nullptr, "%u");
            ImGui::PopItemWidth();
            ImGui::SameLine();
            if (ImGui::Button("Remove") && !data->empty())
            {
                auto buffer = this->beginEdit();
                m_delIdMin = std::max(m_delIdMin, (unsigned)0);
                m_delIdMax = std::min(m_delIdMax, (unsigned)buffer->size());
                if (m_delIdMax > m_delIdMin)
                    buffer->erase(buffer->begin() + m_delIdMin, buffer->begin() + m_delIdMax);
                this->endEdit();
            }

            ImGui::EndPopup();
        }

        ImGui::PopID();
    }

private:
    unsigned m_nbElem;
    unsigned m_insertId;
    unsigned m_delIdMin;
    unsigned m_delIdMax;
};

}
