#include <chrono>
#include <mutex>
#include <filesystem>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/visual/custom_gui/MainMenuBar.h>

namespace assist::visual {

class SaveLoadViewImgui : public core::Context::SaveLoadCallback, public MainWindow::WindowBackendCallback, public core::Context::ContextModificationCallback {
public:

    SaveLoadViewImgui()
    : m_rootElement(NULL) {}

    bool callback_backend(WindowBackend * b) override {
        if (b==NULL) return false;
        loadBackend(b);
        return true;
    }

    void node_created(core::BaseNode::SPtr obj,size_t obj_id) override {
        if (m_rootElement==NULL) return;
        for (auto it=m_rootElement->childs().cbegin();it!=m_rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (e->Value() == "Context") {
                for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
                    core::helper::TreeElement::SPtr c = *it;
                    size_t id;

                    if (c->Attribute("id")) {
                        c->getAttribute("id",id);
                        if (id == obj_id) {
                            obj->internalData().setXmlElements(c);
                        }
                    }
                }
            }
        }
    }

    void node_id_changed(core::BaseNode::SPtr obj,size_t new_id,size_t /*prev_id*/) override {
        if (m_rootElement==NULL) return;
        for (auto it=m_rootElement->childs().cbegin();it!=m_rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (e->Value() == "Context") {
                for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
                    core::helper::TreeElement::SPtr c = *it;
                    if (! c->Attribute("id")) continue;

                    size_t id = 0;
                    c->getAttribute("id",new_id);
                    if (id == new_id) {
                        obj->internalData().setXmlElements(c);
                    }
                }
            }
        }
    }

    void node_delete(core::BaseNode::SPtr ) override {}

    void callback_load(const std::string & filename) override {
        std::string viewfile;
        if(core::helper::FileRepository::getParentDirectory(filename) == "") //if empty, no / at start
        {
            viewfile = "." + core::helper::FileRepository::fileName(filename) + std::string(".view");
        }
        else
        {
            viewfile = core::helper::FileRepository::getParentDirectory(filename) + "/." +
                                   core::helper::FileRepository::fileName(filename) + std::string(".view");
        }

        if(loadView(viewfile) ||
            loadView(filename + std::string(".view")))
        {
            std::cout << " -> View file loaded !" << std::endl;
        }
    }

    void callback_save(const std::string & filename) override {
        std::string viewfile = core::helper::FileRepository::getParentDirectory(filename) + "/." +
                               core::helper::FileRepository::fileName(filename) + std::string(".view");
        if(saveView(viewfile))
            std::cout << " -> View file saved !" << std::endl;
    }


    bool loadView(const std::string & filename) {
        if (! core::helper::XmlLoader::load_document(m_rootElement,filename)) {
            std::cout << "cannot parse view filename = " << filename << std::endl;
            return false;
        }

        for (auto it=m_rootElement->childs().cbegin();it!=m_rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;

            if (e->Value() == "CustomGui") {
                BaseCustomGUI::clear_custom_gui();

                for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
                    createCustomGuiFromXml(*it);
                }
            } else if (e->Value() == "Menu") {
                for (auto it=e->childs().cbegin();it!=e->childs().cend();it++) {
                    createMenuFromXml(*it);
                }
            } else if (e->Value() == "Context") {
                loadContextInternalData(e);
            } else if (e->Value() == "Root") {
                core::Context::getRootContext()->internalData().loadFromXml(e);
            }
        }

        if (MainWindow::getBackend()) {
            loadBackend(MainWindow::getBackend());
        }

        return true;
    }

    void loadBackend(WindowBackend * b) {
        if (m_rootElement==NULL) return;

        for (auto it=m_rootElement->childs().cbegin();it!=m_rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;
            if (e->Value() == b->getClassName()) b->loadFromXml(e);
        }
    }

    void createMenuFromXml(core::helper::TreeElement::SPtr e) {
        for (unsigned i=0; i<MainMenuBar::getMenuBar()->getMenuItems().size();i++) {
            if (MainMenuBar::getMenuBar()->getMenuItems()[i]->getClassName() == e->Value()) {
                MainMenuBar::getMenuBar()->getMenuItems()[i]->loadFromXml(e);
            }
        }
    }

    void createCustomGuiFromXml(core::helper::TreeElement::SPtr e) {
        std::map<std::string,std::string> params;
        for (auto it=e->attributes().cbegin();it!=e->attributes().cend();it++) {
            if (it->first == "name") continue;
            if (it->first == "id") continue;

            params[it->first] = it->second;
        }

        BaseCustomGUI * CGUI = CustomGUIFactory::getFactory()->createCustomGUI(e->Value(),params);
        if (CGUI)  {
            if (e->Attribute("id")) {
                long id;
                e->getAttribute("id",id);
                CGUI->setId(id);
            }
            if (e->Attribute("name")) {
                std::string name;
                e->getAttribute("name",name);
                CGUI->setName(name);
            }

            CGUI->loadFromXml(e);

        } else std::cerr << "Error cannot create custom GUI with type " << e->Value() << std::endl;
    }

    void saveCustomGui(BaseCustomGUI::SPtr gui, core::helper::TreeElement::SPtr currXmlElem) {
        core::helper::TreeElement::SPtr component = core::helper::TreeElement::create(gui->getClassName());

        component->setAttribute("name", gui->getName().c_str());
        component->setAttribute("id", gui->getId());

        for (auto itd=gui->getParams().cbegin();itd!=gui->getParams().cend();itd++) {
            auto d = (*itd);
            component->setAttribute(d->getName(), d->getValueString());
        }

        gui->saveToXml(component);

        currXmlElem->insertEndChild(component);
    }

    bool saveView(const std::string & filename) {
        std::cout << "Saving view in : " << filename << " ... " << std::endl;

        core::helper::TreeElement::SPtr node = core::helper::TreeElement::create("Node");

        core::helper::TreeElement::SPtr custom_gui = core::helper::TreeElement::create("CustomGui");
        for (auto it = BaseCustomGUI::getCustomGui().cbegin();it != BaseCustomGUI::getCustomGui().cend();it++) {
            saveCustomGui(*it, custom_gui);
        }
        if (custom_gui->childs().size()) node->insertEndChild(custom_gui);

        core::helper::TreeElement::SPtr menu_gui = core::helper::TreeElement::create("Menu");
        for (unsigned i=0; i<MainMenuBar::getMenuBar()->getMenuItems().size();i++) {
            MainMenuBar::getMenuBar()->getMenuItems()[i]->saveToXml(menu_gui);
        }
        if (menu_gui->childs().size()) node->insertEndChild(menu_gui);

        //Save context
        if (MainWindow::getBackend()) MainWindow::getBackend()->saveToXml(node);

        //Save context
        saveContextViewToXML(node,core::Context::getRootContext());

        if (! core::helper::XmlLoader::save_document(node,filename))
        {
            std::cout << "WARNING : Failed to save view file ! "<<std::endl;
            return false;
        }

        std::cout << "View saving complete ! "<<std::endl;

        return true;
    }

    void setNodeInternalData(core::helper::TreeElement::SPtr rootElement) {

        for (auto it=rootElement->childs().cbegin();it!=rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;
            size_t id;
            e->getAttribute("id",id);

            if (e->Value() == std::string("Node")) {
                auto n = core::Context::getRootContext()->getNode(id).lock();
                if (n!=NULL) {
                    n->internalData().setXmlElements(e);

                    //Load params
                    std::vector<core::helper::TreeElement::SPtr> toRemove;
                    for (auto itp=e->childs().cbegin();itp!=e->childs().cend();itp++) {
                        if ((*itp)->Value()=="Params") {
                            std::string name;
                            (*itp)->getAttribute("name",name);

                            auto p = n->getParam(name).lock();
                            if (p) p->internalData().loadFromXml(*itp);

                            toRemove.push_back(*itp);
                        }
                    }

                    for (unsigned i=0;i<toRemove.size();i++) {
                        e->removeChild(toRemove[i]);
                    }
                }
            } else if (e->Value() == std::string("Group")) {
                auto n = core::Context::getRootContext()->getGroup(id);
                if (n!=NULL) n->internalData().setXmlElements(e);
            } else {
                std::cerr << "Cannot read object type " << e->Value() << std::endl;
            }

//            if(core::TaskNode::SPtr taskNode=core::Context::getRootContext()->getTask(id).lock()) taskNode->internalData().setXmlElements(e);
//            else if(core::BaseDataNode::SPtr dataNode=core::Context::getRootContext()->getData(id).lock()) dataNode->internalData().setXmlElements(e);
//            else std::cout<<"XmlLoader ERROR : could not find data with id "<<e->Attribute("id")<<" while loading the view."<<std::endl;
        }
    }

    void loadContextInternalData(core::helper::TreeElement::SPtr rootElement) {
        setNodeInternalData(rootElement);
    }

    void saveContextViewToXML(core::helper::TreeElement::SPtr node, core::Context * ctx) {
        core::helper::TreeElement::SPtr root = core::helper::TreeElement::create("Root");
        ctx->internalData().saveToXml(root);
        node->insertEndChild(root);

        core::helper::TreeElement::SPtr context = core::helper::TreeElement::create("Context");

        //First we export datas
        for (auto it=ctx->getNodes().cbegin();it!=ctx->getNodes().cend();it++)
        {
            core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create("Node");
            _elem->setAttribute("id", (*it)->getId());
            _elem->setAttribute("class", (*it)->getClassName());

            (*it)->internalData().saveToXml(_elem);

            //Save params
            for (auto itp=(*it)->getParams().cbegin();itp!=(*it)->getParams().cend();itp++) {
                core::helper::TreeElement::SPtr params = core::helper::TreeElement::create("Params");
                params->setAttribute("name",(*itp)->getName());

                (*itp)->internalData().saveToXml(params);

                if (params->childs().size())
                    _elem->insertEndChild(params);
            }


            context->insertEndChild(_elem);
        }

//        for (auto it=ctx->getGroups().cbegin();it!=ctx->getGroups().cend();it++)
//        {
//            core::helper::TreeElement::SPtr _elem = core::helper::TreeElement::create("Group");
//            _elem->setAttribute("id", (*it)->getId());
//            saveNodeInternalData((*it)->internalData() ,context,_elem);
//        }

        node->insertEndChild(context);
    }

private:
    core::helper::TreeElement::SPtr m_rootElement;
};


static SaveLoadViewImgui s_callback_imgui;

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
//    core::Context::getRootContext()->setSaveLoadCallback(&s_callback_imgui);
    MainWindow::addWindowBackendCallback(&s_callback_imgui);
}

}
