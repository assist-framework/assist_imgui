#include <assist/visual/custom_gui/CustomGUI/MainMenuBar.h>
#include <assist/visual/custom_gui/CustomGUI/CustomGuiContext.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/visual/custom_gui/CustomGUI/Utils.h>

namespace assist::visual {

MainMenuBar * MainMenuBar::getMenuBar() {
    static MainMenuBar m_menu;
    return & m_menu;
}

class MenuFile : public MenuBarItem {
public:

    void draw(MainWindow * /*mw*/) override {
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
        std::cout << "Loading file " << filename<<" ..."<<std::endl;
        if(core::Context::getRootContext()->loadXML(filename))
        {
            std::cout << " -> File : " << filename<<" loaded !"<<std::endl;
            if (std::filesystem::exists(filename + std::string(".view")))
            {
                std::cout << " -> Trying view file ...";

                if(loadView(filename + std::string(".view")))
                {
                    std::cout << " -> View file loaded !" << std::endl;
    //                    reinitVisu();
                }
            }
        }
    }

    bool loadView(const std::string & filename)
    {
        core::helper::TreeElement::SPtr rootElement = MainMenuBar::getMenuBar()->getLoadView();

        if (! core::helper::XmlLoader::load_document(rootElement,filename)) {
            std::cout << "cannot parse view filename = " << filename << std::endl;
            return false;
        }

        //Last pass to initialize the datas
        for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (std::string(e->Value()) == std::string("RequiredPlugin")) continue;

            if (std::string(e->Value()) == std::string("Context")) //Context
            {
                ctx->internalData().setXmlElements(e);
            }
            else if (std::string(e->Value()) == std::string("DataNode")) //If it is a DataNode
            {
                core::BaseDataNode::SPtr dataNode=NULL;
                if (e->Attribute("id")) {
                    size_t id;
                    std::stringstream ss(e->Attribute("id"));
                    ss>>id;
                    dataNode = ctx->getData(id).lock();
                } else {
                    std::cerr << "Warning loading object without id. It will not be supported soon" << std::endl;
                    std::string dataName = std::string( e->Attribute("name"));
                    dataNode = ctx->getData(dataName).lock();
                }

                if(dataNode)
                    dataNode->internalData().setXmlElements(e);
                else
                    std::cout<<"XmlLoader ERROR : could not find data with id "<<e->Attribute("id")<<" while loading the view."<<std::endl;
            }
            else
            {//Task node

                TaskNode::SPtr task;
                if (e->Attribute("id")) {
                    size_t id;
                    std::stringstream ss(e->Attribute("id"));
                    ss>>id;
                    task = ctx->getTask(id).lock();
                } else {
                    std::cerr << "Warning loading object without id. It will not be supported soon" << std::endl;
                    std::string dataName = std::string( e->Attribute("name"));
                    task = ctx->getTask(dataName).lock();
                }

                if(task) task->internalData().setXmlElements(e);
                else std::cout<<"XmlLoader ERROR : could not find task with id "<<e->Attribute("id")<<" while loading the view."<<std::endl;

            }

        }

        return true;

    }


    bool saveView(const std::string & filename)
    {
        std::cout << "Saving view in : " << filename << " ... " << std::endl;

        helper::TreeElement::SPtr node = helper::TreeElement::create("Node");

        //Save context
        helper::TreeElement::SPtr elem = helper::TreeElement::create("Context");
        saveNodeInternalData(ctx->internalData() ,node,elem);
        saveContextViewToXML(node,ctx);

        if (! helper::XmlLoader::save_document(node,filename))
        {
            std::cout << "WARNING : Failed to save view file ! "<<std::endl;
            return false;
        }

        std::cout << "View saving complete ! "<<std::endl;

        return true;
    }

    void saveContextViewToXML(helper::TreeElement::SPtr node,const  Context *ctx)
    {
        const auto & datas = ctx->getDatas();
        const auto & tasks = ctx->getTasks();

        //First we export datas
        for (auto it=datas.cbegin();it!=datas.cend();it++)
        {
            helper::TreeElement::SPtr _elem = helper::TreeElement::create("DataNode");
            _elem->setAttribute("id", (*it)->getId());

            saveNodeInternalData((*it)->internalData() ,node,_elem);
        }
        //Then we export task
        for (auto it=tasks.cbegin();it!=tasks.cend();it++)
        {
            helper::TreeElement::SPtr _elem = helper::TreeElement::create((*it)->getClassName());
            _elem->setAttribute("id", (*it)->getId());

            saveNodeInternalData((*it)->internalData() ,node,_elem);
        }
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
        if (assist::core::Context::getRootContext()->saveXML(scene)) {
            assist::core::Context::getRootContext()->saveView(scene + std::string(".view"));
    //            fw->save(scene);
        }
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

    void draw(MainWindow * /*mw*/) override {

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

    void draw(MainWindow * mw) override {
//        CustomGuiContext::SPtr gui_ctx = core::Context::getRootContext()->internalData().get<CustomGuiContext>().lock();
//        if (gui_ctx) {
            if (MainWindow::getBackend()->getWindow(&gui_ctx)) {
                if (ImGui::MenuItem("Hide Window Editor")) {
                    MainWindow::getBackend()->setWindow(&gui_ctx,NULL);
                    MainMenuBar::getMenuBar()->setMainWindow(NULL);
                }
            } else {
                if (ImGui::MenuItem("Show Window Editor")) {
                    MainWindow::getBackend()->setWindow(&gui_ctx,mw);
                    MainMenuBar::getMenuBar()->setMainWindow(mw);
                }
            }
//        }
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

