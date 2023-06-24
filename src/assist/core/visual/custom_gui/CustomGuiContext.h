#pragma once

#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/model/Base.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/core/Utils.h>
#include <assist/core/visual/ImExternalWindow.h>
#include <assist/core/visual/ImGuiWindow.h>

namespace assist::visual {

class CustomGuiContext : public visual::BaseCustomGUI {
    friend class core::InternalDataContainer;

public:

    CustomGuiContext()
    : visual::BaseCustomGUI()
    , m_custom_create_idx(0)
    , m_move_window(NULL) {
        m_custom_gui.insert(this);
    }

//    const std::string & getName() const { return "CustomGuiContext"; }

//	~CustomGuiContext() = default;

//	inline bool setGUI(BaseCustomGUI * ptr)
//	{
//		if(assist::core::utils::getObjectFromName(ptr->getName(),m_guiItems)) return false;
//		return m_guiItems.insert(ptr).second;
//	}


//	inline BaseCustomGUI* getGui(std::string guiName)
//	{
//		return assist::core::utils::getObjectFromName(guiName,m_guiItems);
//	}


//	std::set<BaseCustomGUI* >& getGuiItems()
//	{
//		return m_guiItems;
//	}

//    virtual core::InternalDataContainer & internalData() { return m_internalDatas; }

	static CustomGuiContext* getGUIContext();

    virtual void loadFromXml(TiXmlElement * loadedInternalData) override {
//        for (TiXmlElement *e = loadedInternalData->FirstChildElement(); e != NULL; e = e->NextSiblingElement()) {
//            if (e->Value() == std::string("Window")) {
//                std::string type = e->Attribute("className");
//                if (type == std::string("CustomGuiContext")) continue;

//                BaseCustomGUI * CGUI = CustomGUIFactory::getFactory()->createCustomGUI(type);
//                if (CGUI == NULL) {
//                    std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
//                    continue;
//                }

//                m_custom_gui.insert(CGUI);
//            }
//        }

//        std::map<std::string, WindowGuiItem*> map_windows;
//        for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
//            MainWindow* w = it->second;

//            if (auto ew = dynamic_cast<ImExternalMainWindow*>(w))
//                ew->close_window();
//            else if (auto mw = dynamic_cast<ImGuiMainWindow*>(w)) {
//                if (loadedInternalData->Attribute("main_window")) {
//                    std::string main_window_name = loadedInternalData->Attribute("main_window");

//                    mw->setName(main_window_name);
//                    map_windows[main_window_name] = mw;
//                }

//                if (loadedInternalData->Attribute("main_window_frequency")) {
//                    std::istringstream buffer(loadedInternalData->Attribute("main_window_frequency"));
//                    double freq;
//                    buffer >> freq;
//                    mw->setFrequency(freq);
//                }
//            }
//        }

//        for (TiXmlElement *e = loadedInternalData->FirstChildElement(); e != NULL; e = e->NextSiblingElement()) {
//            if (e->Value() == std::string("Window")) {
//                std::cout << "CREATE EXTERNAL WINDOW NOT YET IMPLEMENT AT LOAD" << std::endl;
//            }
//        }

        assist::core::helper::Scheduler::executeLater([this] {
            for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
                MainWindow* w = it->second;
                if (auto mw = dynamic_cast<ImGuiMainWindow*>(w)) {
                    for (auto it=m_custom_gui.cbegin();it!=m_custom_gui.cend();it++) {
                        if ((*it) == this) continue;
                        (*it)->setWindow(mw);
                    }

                    if (mw->getCustomWindows().empty())
                        setWindow(mw);
                }
            }
        });

        for (TiXmlElement *e = loadedInternalData->FirstChildElement(); e != NULL; e = e->NextSiblingElement()) {
            if (e->Value() == std::string("CustomGui")) {
                if (! e->Attribute("className")) {
                    std::cerr << "Error canot create custom_gui without type" << std::endl;
                    continue;
                }
                std::string type = e->Attribute("className");
                if (type == std::string("CustomGuiContext")) continue;

                BaseCustomGUI * CGUI = CustomGUIFactory::getFactory()->createCustomGUI(type);
                if (CGUI == NULL) {
                    std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
                    continue;
                }

                m_custom_gui.insert(CGUI);

//                if (e->Attribute("window")) {
//                    std::string window = e->Attribute("window");
//                    auto it = map_windows.find(window);

//                    if (it == map_windows.cend()) {
//                        std::cerr << "Error window " << window << " is not created" << std::endl;
//                    } else {
//                        CGUI->setWindow(it->second);
//                    }
//                }
            }
        }

    }

    virtual void saveToXml(TiXmlElement&  currXmlElem) override
    {

        TiXmlElement internalDataXml(this->getName());

        for (auto itdp = this->getParams().cbegin(); itdp != this->getParams().cend(); itdp++)
            internalDataXml.SetAttribute((*itdp)->getName(), (*itdp)->getValueString());
//        internalDataXml.SetAttribute((*itdp)->getName(), (*itdp)->getValueString());

        std::vector<WindowGuiItem*> windows;
        for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
            MainWindow* w = it->second;

//            if (auto * ew = dynamic_cast<WindowGuiItem*>(w)) {
//                windows.push_back(ew);
//            }

            if (auto ew = dynamic_cast<ImExternalMainWindow*>(w)) {
                windows.push_back(ew);
                TiXmlElement component("ExternalWindow");
                component.SetAttribute("name", ew->getName());
                component.SetAttribute("frequency", ew->getFrequency());
                internalDataXml.InsertEndChild(component);
            } else if (auto mw = dynamic_cast<ImGuiMainWindow*>(w)) {
//                map_windows[mw->getName()] = mw;
                windows.push_back(mw);
                internalDataXml.SetAttribute("main_window", mw->getName());
                internalDataXml.SetAttribute("main_window_frequency", mw->getFrequency());
            }
        }

        for (auto it=m_custom_gui.cbegin();it!=m_custom_gui.cend();it++) {
            BaseCustomGUI * object = (*it);

            TiXmlElement component("CustomGui");

            component.SetAttribute("className", object->getClassName());
            for (auto itd=object->getParams().cbegin();itd!=object->getParams().cend();itd++) {
                auto d = (*itd);

                component.SetAttribute(d->getName(), d->getValueString());
            }

            if (object->getWindow())
                component.SetAttribute("window", object->getWindow()->getName());

            internalDataXml.InsertEndChild(component);
        }


        currXmlElem.InsertEndChild(internalDataXml);
    }


//	void delGUI(BaseCustomGUI* gui)
//	{
//		auto it = m_guiItems.find(gui);
//		if( it != m_guiItems.end())
//		{
//			m_guiItems.erase(it);
//			delete gui;
//		}
//    }

//    MainWindow::MainWindowParams * p = main_w->internalData().get<MainWindow::MainWindowParams>()

    void draw_parametrize(BaseCustomGUI* gui) {
        bool continue_parametrize = true;
        if (ImGui::Begin(gui->getName().c_str(),&continue_parametrize)) {
            for (auto it = gui->getParams().cbegin(); it != gui->getParams().cend(); it++)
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

            if(gui->getParams().empty())
                ImGui::TextWrapped("No parameter available");

            ImGui::End();
        }

        if (!continue_parametrize)
            m_to_parametrize.erase(gui);
    }


    void draw() {
        std::vector<WindowGuiItem*> windows;

        for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
            MainWindow* w = it->second;

            if (auto * ew = dynamic_cast<WindowGuiItem*>(w)) {
                windows.push_back(ew);
            }
        }

        ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::Text("Windows:");
        for (unsigned i=0;i<windows.size();i++) {
            ImGui::SetCursorPosX(50);

            WindowGuiItem * main_w = windows[i];
            ImGui::PushID(main_w);

            std::vector<char> buf;
            unsigned size = main_w->getName().size()+64;
            buf.resize(size);
            memcpy(buf.data(),main_w->getName().c_str(),main_w->getName().size());
            ImGui::PushItemWidth(400);
            if (ImGui::InputText("name", buf.data(),size,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setName(buf.data());
            }
            ImGui::PopItemWidth();

            ImGui::SameLine();
            double f = main_w->getFrequency();
            ImGui::PushItemWidth(200);
            if (ImGui::InputDouble("Frequency", &f,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setFrequency(f);
            }
            ImGui::PopItemWidth();

            ImGui::PopID();
        }

        ImGui::Separator();

//        ImGui::SetCursorPosX(p[0]);
        ImGui::Text("Custom Gui:");

        ImGui::SameLine();

        std::vector<std::string> custom_gui;
        for( auto el : CustomGUIFactory::getEntries() ) {
            custom_gui.push_back(el.first);
        }
        ImGui::PushItemWidth(200);
        visual::comboSelection(custom_gui,m_custom_create_idx,"");
        ImGui::PopItemWidth();

        ImGui::SameLine();
        if (ImGui::Button("Create")) {
            if (m_custom_create_idx<custom_gui.size()) {
                auto gui = CustomGUIFactory::createCustomGUI(custom_gui[m_custom_create_idx]);
                if (gui) {
                    m_custom_gui.insert(gui);
                    if (getWindow()) gui->setWindow(getWindow());
                }
            }
        }


//        double y = ImGui::GetCursorPosY();
//        unsigned w = 0;
        bool openpopup = false;
        for (auto it=m_custom_gui.begin();it!=m_custom_gui.cend();it++) {
            auto * custom_gui = (*it);

            ImGui::PushID(custom_gui);
//            ImGui::SetCursorPos(ImVec2(50,y));
            ImGui::SetCursorPosX(50);
            ImGui::Text("%s", custom_gui->getName().c_str());

//            ImGui::SetCursorPos(ImVec2(300,y));
//            ImGui::BeginChild("MoveMenu",ImVec2(300,0));

            ImGui::SameLine();
//            ImGui::SetCursorPosX(400);
            if (ImGui::Button("Parametrize")) {
                m_to_parametrize.insert(custom_gui);
            }
            ImGui::SameLine();
            if (custom_gui!=this) {
                if (ImGui::Button("Delete")) {
                    custom_gui->setWindow(NULL);
                    m_custom_gui.erase(custom_gui);
                    delete custom_gui;
                }
            }

            ImGui::SameLine();
//            ImGui::SetCursorPosX(ImGui::GetContentRegionAvail().x-100);
//            ImGui::SetCursorPosX(600);

            //Need to be outside of push/pop id
            if (ImGui::Button("Move >")) {
                m_move_window = custom_gui;
                openpopup = true;
            }
            ImGui::PopID();

//            w+=20;
        }

        if (openpopup)
            ImGui::OpenPopup("MoveToWindow");

        if (m_move_window && ImGui::BeginPopup("MoveToWindow")) {
            for (unsigned i=0;i<windows.size();i++) {
                if (m_move_window->getWindow() == windows[i]) continue;

                if (ImGui::MenuItem(windows[i]->getName().c_str())) {
                    m_move_window->setWindow(windows[i]);
                }
            }
            if (ImGui::MenuItem("New window")) {
                assist::core::helper::Scheduler::executeLater([this,custom_gui] {
                    ImExternalMainWindow * window_glfw = assist::visual::MainWindow::create<assist::visual::ImExternalMainWindow>("external_window", false, 25, "external_window");
                    if (window_glfw==NULL) {
                        std::cerr << "Cannot create external glfw window" << std::endl;
                        return;
                    }
                    m_move_window->setWindow(window_glfw);
                });
            }
        } else m_move_window = NULL;

        std::set<BaseCustomGUI*> draw_p = m_to_parametrize;
        for (auto it=draw_p.begin();it!=draw_p.end();it++) {
            draw_parametrize(*it);
        }

        ImGui::Separator();
    }

    const std::type_info& getTypeInfo() const {
        return typeid(*this);
    }

    void add_custom_gui(BaseCustomGUI* c) {
        m_custom_gui.insert(c);
    }

private:

//    CustomGuiContext() {}


//	std::set<BaseCustomGUI* > m_guiItems;
//	core::InternalDataContainer m_internalDatas;
    std::set<BaseCustomGUI*> m_custom_gui;
    std::set<BaseCustomGUI*> m_to_parametrize;
    unsigned m_custom_create_idx;
    BaseCustomGUI* m_move_window;
};

}
