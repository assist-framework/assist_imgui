#include <assist/visual/custom_gui/MainMenuBar.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/Utils.h>

namespace assist::visual {

MainMenuBar * MainMenuBar::getMenuBar() {
    static MainMenuBar * m_menu = NULL;
    if (m_menu==NULL) m_menu = new MainMenuBar();
    return m_menu;
}

class MenuFile : public MenuBarItem, public core::Context::SaveLoadCallback {
public:

    MenuFile()
    : m_saveAsFileDialog(ImGuiFileBrowserFlags_EnterNewFilename|ImGuiFileBrowserFlags_CloseOnEsc|ImGuiFileBrowserFlags_CreateNewDir){
        core::Context::getRootContext()->setSaveLoadCallback(this);
    }

    void draw_menu(MainWindow * /*mw*/) override {
        testKeys();

        doLoadSave();

        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Open"))
            {
                doOpen();
            }

            std::string scene = assist::core::helper::FileRepository::getScenePath();
            if (!scene.empty())
            {
                if (ImGui::MenuItem("Save"))
                {
                    doSave(scene);
                }
            }

            if (ImGui::MenuItem("Save as"))
            {
                doSaveAs();
            }

            ImGui::EndMenu();
        }
    }

    void testKeys() {
        //Save
        if(testCtrl_plus_Key(ImGuiKey_S))
        {
            if (assist::core::helper::FileRepository::getScenePath().empty())
                doSaveAs();
            else
                doSave(assist::core::helper::FileRepository::getScenePath());
        }
    }


    void load(const std::string & filename) {
        core::Context::getRootContext()->loadXML(filename);
    }

    bool callback_load(const std::string & filename) {
        if(! loadView(filename + std::string(".view"))) return false;

        std::cout << " -> View file loaded !" << std::endl;

        return true;
    }

    bool loadView(const std::string & filename) {
        core::helper::TreeElement::SPtr rootElement;

        if (! core::helper::XmlLoader::load_document(rootElement,filename)) {
            std::cout << "cannot parse view filename = " << filename << std::endl;
            return false;
        }

        MainWindow::getBackend()->loadFromXml(rootElement);

        for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            for (unsigned i=0; i<MainMenuBar::getMenuBar()->getMenuItems().size();i++) {
                if (e->Value() == std::string(MainMenuBar::getMenuBar()->getMenuItems()[i]->getClassName())) {
                    MainMenuBar::getMenuBar()->getMenuItems()[i]->loadFromXml(e);
                }
            }
        }


        loadNodeInternalData(rootElement);

        return true;
    }

    void loadNodeInternalData(core::helper::TreeElement::SPtr rootElement) {
        //Last pass to initialize the datas
        for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (std::string(e->Value()) == std::string("Context")) {
                core::Context::getRootContext()->loadInternalData(e);
            }
#ifndef COMPATIBILITY
            //Temporary load for compatibility
            else if (e->Attribute("id")) {
                core::Context::getRootContext()->setNodeInternalData(e);
            }
#endif
        }
    }

    bool callback_save(const std::string & filename) override {
        if(! saveView(filename + std::string(".view"))) return false;

        std::cout << " -> View file saved !" << std::endl;

        return true;
    }

    bool saveView(const std::string & filename) {
        std::cout << "Saving view in : " << filename << " ... " << std::endl;

        core::helper::TreeElement::SPtr node = core::helper::TreeElement::create("Node");

        //Save context
        MainWindow::getBackend()->saveToXml(node);
        for (unsigned i=0; i<MainMenuBar::getMenuBar()->getMenuItems().size();i++) {
            MainMenuBar::getMenuBar()->getMenuItems()[i]->saveToXml(node);
        }
        saveContextViewToXML(node,core::Context::getRootContext());

        if (! core::helper::XmlLoader::save_document(node,filename))
        {
            std::cout << "WARNING : Failed to save view file ! "<<std::endl;
            return false;
        }

        std::cout << "View saving complete ! "<<std::endl;

        return true;
    }

    bool saveNodeInternalData(const core::InternalDataContainer&  IDC ,core::helper::TreeElement::SPtr globalXmlElem,core::helper::TreeElement::SPtr currXmlElem)
    {
        bool hasParametricInternalData = false;

        for (auto itd=IDC.cbegin();itd!=IDC.cend();itd++)
        {
            std::shared_ptr<core::InternalDataContainer::InternalData> d = (*itd).second;

            core::InternalDataContainer::InternalDataWithParams *intDataWithParams = dynamic_cast<core::InternalDataContainer::InternalDataWithParams *>(d.get());

            //If internal data is parametric, then it is meaningful to save it;
            if (intDataWithParams)
            {
                intDataWithParams->saveToXml(currXmlElem);
                hasParametricInternalData = true;
            }

        }

        //Save back all the unused XML elements
        for (auto it=IDC.getXmlElements()->childs().cbegin();it!=IDC.getXmlElements()->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;
            hasParametricInternalData  = true;
            currXmlElem->insertEndChild(e);
        }

        //If there have been parametrincInternalData, push the node
        if(hasParametricInternalData)
        {
            globalXmlElem->insertEndChild(currXmlElem);
        }
        return hasParametricInternalData;
    }

    void saveContextViewToXML(core::helper::TreeElement::SPtr node, core::Context * ctx) {
        core::helper::TreeElement::SPtr context = core::helper::TreeElement::create("Context");

//        const auto & datas = ctx->getDatas();
//        const auto & tasks = ctx->getTasks();

        //First we export datas
        for (auto it=ctx->getNodes().cbegin();it!=ctx->getNodes().cend();it++)
        {
            core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create("Node");
            _elem->setAttribute("id", (*it)->getId());

            saveNodeInternalData((*it)->internalData() ,context,_elem);
        }
//        //Then we export task
//        for (auto it=tasks.cbegin();it!=tasks.cend();it++)
//        {
//            core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create("TaskNode");
//            _elem->setAttribute("id", (*it)->getId());

//            saveNodeInternalData((*it)->internalData() ,context,_elem);
//        }


        node->insertEndChild(context);
    }

    inline void doLoadSave() {
        m_openFileDialog.Display();
        m_saveAsFileDialog.Display();

        if(m_openFileDialog.HasSelected())
        {
            load(m_openFileDialog.GetSelected().string());
            m_openFileDialog.ClearSelected();
            m_openFileDialog.Close();

        }

        if(m_saveAsFileDialog.HasSelected())
        {
            doSave(m_saveAsFileDialog.GetSelected().string());
            m_saveAsFileDialog.ClearSelected();
            m_saveAsFileDialog.Close();
        }
    }

    inline void doOpen() {
        m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
        m_openFileDialog.SetTitle("Open assist file");
        m_openFileDialog.SetTypeFilters({ ".flow" });
        if(!m_openFileDialog.IsOpened())
            m_openFileDialog.Open();
        // (optional) set browser properties

    }

    inline void doSave(const std::string & scene) {
        assist::core::Context::getRootContext()->saveXML(scene);
    }

    inline void doSaveAs() {
        m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
    //		fileDialog.
        m_saveAsFileDialog.SetTitle("Save assist file");
        m_saveAsFileDialog.SetTypeFilters({ ".flow" });
        if(!m_saveAsFileDialog.IsOpened())
            m_saveAsFileDialog.Open();

        // (optional) set browser properties

    }

private:

    ImGui::FileBrowser m_openFileDialog;
    ImGui::FileBrowser m_saveAsFileDialog;
};

class MenuPlugin : public MenuBarItem {
public:


    void doLoadPlugin() {
        m_pluginFileDialog.SetPwd(assist::core::helper::PluginRepository::getPluginDirPath());

        // (optional) set browser properties
        m_pluginFileDialog.SetTitle("Open assist library");
        m_pluginFileDialog.SetTypeFilters({ ".so" });
        if(!m_pluginFileDialog.IsOpened())
            m_pluginFileDialog.Open();
    }

    void draw_menu(MainWindow * /*mw*/) override {

        m_pluginFileDialog.Display();

        if(m_pluginFileDialog.HasSelected())
        {
            std::cout << "Loading lib : " << m_pluginFileDialog.GetSelected().string() << " ..."<< std::endl;
            core::helper::PluginRepository::load_plugin(m_pluginFileDialog.GetSelected().string());
            m_pluginFileDialog.ClearSelected();
            m_pluginFileDialog.Close();
        }

        if (ImGui::BeginMenu("Plugins"))
        {
            if (ImGui::MenuItem("load..."))
            {
                doLoadPlugin();
            }

            std::set<std::string> plugins;
            core::helper::PluginRepository::getLoadedPlugins(plugins);
            for (auto it = plugins.cbegin(); it != plugins.cend(); it++)
            {
                ImGui::MenuItem((*it).c_str());
            }

            std::set<std::string> auto_loaded;
            core::helper::PluginRepository::getAutoLoadedPlugins(auto_loaded);
            if (! auto_loaded.empty()) {
                if (ImGui::BeginMenu("autoload")) {
                    for (auto it = auto_loaded.cbegin(); it != auto_loaded.cend(); it++)
                    {
                        ImGui::MenuItem((*it).c_str());
                    }

                    ImGui::EndMenu();
                }
            }

            std::set<std::string> other_loaded;
            core::helper::PluginRepository::getAllOtherPlugins(other_loaded);
            if (! other_loaded.empty()) {
                if (ImGui::BeginMenu("other")) {
                    for (auto it = other_loaded.cbegin(); it != other_loaded.cend(); it++)
                    {
                        ImGui::MenuItem((*it).c_str());
                    }

                    ImGui::EndMenu();
                }
            }

            ImGui::EndMenu();
        }
    }

private:
    ImGui::FileBrowser m_pluginFileDialog;
};

class MenuContext: public MenuBarItem {
public:

    void draw_menu(MainWindow * mw) override {
        if (MainWindow::getBackend()->getWindow(&gui_ctx)) {
            if (ImGui::MenuItem("Hide Window Editor")) {
//                core::helper::Scheduler::executeLater([this,mw](){
                    MainWindow::getBackend()->setWindow(&gui_ctx,NULL);
//                });
            }
        } else {
            if (ImGui::MenuItem("Show Window Editor")) {
//                core::helper::Scheduler::executeLater([this,mw](){
                    MainWindow::getBackend()->setWindow(&gui_ctx,mw);
//                });
            }
        }
    }

private:
    CustomGuiContext gui_ctx;
};

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    MainMenuBar::getMenuBar()->addMenu<MenuFile>();
    MainMenuBar::getMenuBar()->addMenu<MenuPlugin>();
    MainMenuBar::getMenuBar()->addMenu<MenuContext>();
}

}

