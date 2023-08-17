#pragma once

#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/model/Base.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/core/visual/ImExternalWindow.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/helper/FileRepository.h>

namespace assist::visual {

class CustomGuiContext : public visual::BaseCustomGUI {
    friend class core::InternalDataContainer;

public:

    CustomGuiContext()
    : visual::BaseCustomGUI()
    , m_custom_create_idx(0)
    , m_move_window(NULL)
    {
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

    virtual void loadFromXml(core::helper::TreeElement::SPtr loadedInternalData) override {
        //RESTORE MAIN WINDOW PARAMS
        //Find MainWindow
        ImGuiMainWindow * main_window = NULL;
        for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
            if ((main_window = dynamic_cast<ImGuiMainWindow*>(it->second))) break;
        }

        if (main_window) {
            if (loadedInternalData->Attribute("main_window_name")) {
                main_window->setName(loadedInternalData->Attribute("main_window_name"));
            }

            if (loadedInternalData->Attribute("main_window_frequency")) {
                std::istringstream buffer(loadedInternalData->Attribute("main_window_frequency"));
                double freq;
                buffer >> freq;
                main_window->setFrequency(freq);
            }

            if (loadedInternalData->Attribute("x")) {
                std::istringstream buffer(loadedInternalData->Attribute("x"));
                int val;
                buffer >> val;
                main_window->setPosX(val);
            }

            if (loadedInternalData->Attribute("y")) {
                std::istringstream buffer(loadedInternalData->Attribute("y"));
                int val;
                buffer >> val;
                main_window->setPosY(val);
            }

            if (loadedInternalData->Attribute("w")) {
                std::istringstream buffer(loadedInternalData->Attribute("w"));
                int val;
                buffer >> val;
                main_window->setSizeW(val);
            }

            if (loadedInternalData->Attribute("h")) {
                std::istringstream buffer(loadedInternalData->Attribute("h"));
                int val;
                buffer >> val;
                main_window->setSizeH(val);
            }

            if (loadedInternalData->Attribute("window")) {
                std::string w = loadedInternalData->Attribute("window");

                if (w == main_window->getName())
                    setWindow(main_window);
            }
        } else {
            std::cerr << "Error cannot find main window !!! " << std::endl;
        }

        //CREATE CUSTOM GUI
        for (auto it=loadedInternalData->childs().cbegin();it!=loadedInternalData->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (e->Value() == std::string("ExternalWindow")) continue; // we will do that later

            BaseCustomGUI * CGUI = CustomGUIFactory::getFactory()->createCustomGUI(e->Value());
            if (CGUI) {
                CGUI->loadFromXml(e);

                m_custom_gui.insert(CGUI);
                if (CGUI->p_window.getValue() == main_window->getName()) {
                    CGUI->setWindow(main_window);
                }
            } else {
                std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
            }
        }

        //OPEN EXTERNAL WINDOW (LATER ==> custom gui cannot yet be associated))
        for (auto it=loadedInternalData->childs().cbegin();it!=loadedInternalData->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (e->Value() != std::string("ExternalWindow")) continue; // e have already processed that
            double freq = 25;
            int x = -1;
            int y = -1;
            int w = -1;
            int h = -1;

            std::string name = std::string("external_window_") + std::to_string((long) this);

            if (e->Attribute("name")) {
                name = e->Attribute("name");
            }

            if (e->Attribute("frequency")) {
                std::istringstream buffer(e->Attribute("frequency"));
                buffer >> freq;
            }

            if (e->Attribute("x")) {
                std::istringstream buffer(e->Attribute("x"));
                buffer >> x;
            }

            if (e->Attribute("y")) {
                std::istringstream buffer(e->Attribute("y"));
                buffer >> y;
            }

            if (e->Attribute("w")) {
                std::istringstream buffer(e->Attribute("w"));
                buffer >> w;
            }

            if (e->Attribute("h")) {
                std::istringstream buffer(e->Attribute("h"));
                buffer >> h;
            }

            assist::core::helper::Scheduler::executeLater([this,freq,x,y,w,h,name] {
                std::set<BaseCustomGUI*> my_gui;
                for (auto it = m_custom_gui.begin();it!=m_custom_gui.end();it++) {
                    if ((*it)->p_window.getValue() == name)
                        my_gui.insert(*it);
                }

                if (my_gui.empty()) {
                    std::cerr << "Trying to create an external window without custom gui" << std::endl;
                    return;
                }

                ImExternalMainWindow * window_glfw;
                window_glfw = assist::visual::MainWindow::create<assist::visual::ImExternalMainWindow>(name.c_str(), false, freq);
                if (window_glfw==NULL) {
                    std::cerr << "Cannot create external glfw window" << std::endl;
                    return;
                }

                for (auto it=my_gui.begin();it!=my_gui.end();it++) {
                    (*it)->setWindow(window_glfw);
                }

                if (x!=-1) window_glfw->setPosX(x);
                if (y!=-1) window_glfw->setPosY(y);
                if (w!=-1) window_glfw->setSizeW(w);
                if (h!=-1) window_glfw->setSizeH(h);
            });
        }
    }

    virtual void saveToXml(core::helper::TreeElement::SPtr currXmlElem) override {
        core::helper::TreeElement::SPtr internalDataXml = core::helper::TreeElement::create(this->getName());

        for (auto itdp = this->getParams().cbegin(); itdp != this->getParams().cend(); itdp++)
            internalDataXml->setAttribute((*itdp)->getName(), (*itdp)->getValueString());
//        internalDataXml.SetAttribute((*itdp)->getName(), (*itdp)->getValueString());

        std::vector<BaseImWindow*> windows;
        for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
            MainWindow* w = it->second;

//            if (auto * ew = dynamic_cast<WindowGuiItem*>(w)) {
//                windows.push_back(ew);
//            }

            if (auto ew = dynamic_cast<ImExternalMainWindow*>(w)) {
                windows.push_back(ew);
                core::helper::TreeElement::SPtr component = core::helper::TreeElement::create("ExternalWindow");
                component->setAttribute("name", ew->getName());
                component->setAttribute("frequency", ew->getFrequency());
                component->setAttribute("x", ew->getPosX());
                component->setAttribute("y", ew->getPosY());
                component->setAttribute("w", ew->getSizeW());
                component->setAttribute("h", ew->getSizeH());
                internalDataXml->insertEndChild(component);
            } else if (auto mw = dynamic_cast<ImGuiMainWindow*>(w)) {
//                map_windows[mw->getName()] = mw;
                windows.push_back(mw);
                internalDataXml->setAttribute("main_window_name", mw->getName());
                internalDataXml->setAttribute("main_window_frequency", mw->getFrequency());
                internalDataXml->setAttribute("x", mw->getPosX());
                internalDataXml->setAttribute("y", mw->getPosY());
                internalDataXml->setAttribute("w", mw->getSizeW());
                internalDataXml->setAttribute("h", mw->getSizeH());
            }
        }

        for (auto it=m_custom_gui.cbegin();it!=m_custom_gui.cend();it++) {
            BaseCustomGUI * object = (*it);
            if (object == this) continue; // the object params are stored in the parameters

            core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(object->getClassName());

            object->saveToXml(component);
            internalDataXml->insertEndChild(component);
        }


        currXmlElem->insertEndChild(internalDataXml);
    }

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
        ImGui::PushID(this);
        ImGui::Text("Info:");

        ImGui::SetCursorPosX(50);
        ImGui::Text("Scene : %s",core::helper::FileRepository::getScenePath().c_str());

        auto texed = CustomGUIFactory::getFactory()->getEntries().find("GuiTextEditor");

        if (texed != CustomGUIFactory::getFactory()->getEntries().cend()){
            ImGui::SameLine();
            if (ImGui::Button("Open.flow")) {
                std::map<std::string,std::string> params;
                params["filename"] = core::helper::FileRepository::getScenePath();

                auto gui = CustomGUIFactory::createCustomGUI("GuiTextEditor",params);
                if (gui) {
                    m_custom_gui.insert(gui);
                    if (getWindow()) gui->setWindow(getWindow());

                }
            }

            ImGui::SameLine();
            if (ImGui::Button("Open.vew")) {
                std::map<std::string,std::string> params;
                params["filename"] = core::helper::FileRepository::getScenePath() + ".view";

                auto gui = CustomGUIFactory::createCustomGUI("GuiTextEditor",params);
                if (gui) {
                    m_custom_gui.insert(gui);
                    if (getWindow()) gui->setWindow(getWindow());
                }
            }
        }

        ImGui::SetCursorPosX(50);
        ImGui::Text("Scheduler FPS = %d",core::helper::AdvancedTimer::getSchedulerFPS());


        ImGui::Separator();

//        ImGui::SetCursorPosX(p[0]);
        ImGui::Text("Custom Gui:");

        ImGui::SameLine();

        std::vector<std::string> custom_gui;
        for( auto & el : CustomGUIFactory::getEntries() ) {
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

        std::set<BaseCustomGUI*> toDelete;
        bool openpopup = false;
        for (auto it=m_custom_gui.begin();it!=m_custom_gui.cend();it++) {
            auto * custom_gui = (*it);

            ImGui::PushID(custom_gui);
//            ImGui::SetCursorPos(ImVec2(50,y));
            ImGui::SetCursorPosX(50);
//            ImGui::Text("%s", custom_gui->getName().c_str());

            std::vector<char> buf;
            unsigned size = custom_gui->getName().size()+64;
            buf.resize(size);
            memcpy(buf.data(),custom_gui->getName().c_str(),custom_gui->getName().size());
            ImGui::PushItemWidth(400);
            if (ImGui::InputText("name", buf.data(),size,ImGuiInputTextFlags_EnterReturnsTrue)) {
                custom_gui->setName(buf.data());
            }
            ImGui::PopItemWidth();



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
                    toDelete.insert(custom_gui);
                }
            }

            ImGui::SameLine();
//            ImGui::SetCursorPosX(ImGui::GetContentRegionAvail().x-100);
//            ImGui::SetCursorPosX(600);

            //Need to be outside of push/pop id
            std::string win("No window >");
            if (custom_gui->getWindow())
                win = custom_gui->getWindow()->getName() + " >";

            if (ImGui::Button(win.c_str())) {
                m_move_window = custom_gui;
                openpopup = true;
            }
            ImGui::PopID();

//            w+=20;
        }


        std::vector<BaseImWindow*> windows;
        for (auto it = MainWindow::getMainWindows().cbegin();it!=MainWindow::getMainWindows().cend();it++) {
            MainWindow* w = it->second;
            if (auto * ew = dynamic_cast<BaseImWindow*>(w)) {
                windows.push_back(ew);
            }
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
                    ImExternalMainWindow * window_glfw;
                    std::string name = std::string("external_window_") + std::to_string((long) &window_glfw);
                    window_glfw = assist::visual::MainWindow::create<assist::visual::ImExternalMainWindow>(name.c_str(), false, 25);
                    if (window_glfw==NULL) {
                        std::cerr << "Cannot create external glfw window" << std::endl;
                        return;
                    }
                    m_move_window->setWindow(window_glfw);
                });
            }
            ImGui::EndPopup();
        } else m_move_window = NULL;

        std::set<BaseCustomGUI*> draw_p = m_to_parametrize;
        for (auto it=draw_p.begin();it!=draw_p.end();it++) {
            draw_parametrize(*it);
        }

        ImGui::Separator();
        ImGui::Separator();


//        ImVec2 p = ImGui::GetCursorScreenPos();
        ImGui::Text("Windows:");
        for (unsigned i=0;i<windows.size();i++) {
            ImGui::SetCursorPosX(50);

            BaseImWindow * main_w = windows[i];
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
            ImGui::PushItemWidth(100);
            if (ImGui::InputDouble("Frequency", &f,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setFrequency(f);
            }
            ImGui::PopItemWidth();

            int x = main_w->getPosX();
            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("x", &x,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setPosX(x);
            }
            ImGui::PopItemWidth();

            int y = main_w->getPosY();
            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("y", &y,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setPosY(y);
            }
            ImGui::PopItemWidth();



            int w = main_w->getSizeW();
            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("w", &w,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setSizeW(w);
            }
            ImGui::PopItemWidth();

            int h = main_w->getSizeH();
            ImGui::SameLine();
            ImGui::PushItemWidth(100);
            if (ImGui::InputInt("h", &h,ImGuiInputTextFlags_EnterReturnsTrue)) {
                main_w->setSizeH(h);
            }
            ImGui::PopItemWidth();


            ImGui::PopID();
        }

        for (auto it=toDelete.begin();it!=toDelete.end();it++) {
            (*it)->setWindow(NULL);

            m_custom_gui.erase(*it);
            delete (*it);
        }
        ImGui::PopID();
    }

    const std::type_info& getTypeInfo() const {
        return typeid(*this);
    }

    void add_custom_gui(BaseCustomGUI* c) {
        m_custom_gui.insert(c);
    }

	std::set<BaseCustomGUI*>& getCustomGui()
	{
		return m_custom_gui;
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
