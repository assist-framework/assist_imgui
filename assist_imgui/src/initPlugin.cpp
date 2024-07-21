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

        if(loadView(viewfile)
#ifdef ASSIST_COMPATIBILITY
                || loadView(filename + std::string(".view"))
#endif
           )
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

#ifdef ASSIST_COMPATIBILITY
            if (e->Value() == "Menu") {
                e->setValue("MenuBar");
            } else if (e->Value() == "Context") {
                e->setValue("NodeEditor");
            }
#endif
        }

        if (MainWindow::getBackend()) {
            loadBackend(MainWindow::getBackend());
        }

        core::Context::getRootContext()->internalData().loadFromXml(m_rootElement);

        return true;
    }

    void loadBackend(WindowBackend * b) {
        if (m_rootElement==NULL) return;

        std::vector<core::helper::TreeElement::SPtr> toRemove;
        for (auto it=m_rootElement->childs().cbegin();it!=m_rootElement->childs().cend();it++) {
            core::helper::TreeElement::SPtr e = *it;
            if (e->Value() == b->getClassName()) {
                b->loadFromXml(e);
                toRemove.push_back(e);
            }
        }

        for (unsigned i=0;i<toRemove.size();i++) {
            m_rootElement->removeChild(toRemove[i]);
        }
    }

    bool saveView(const std::string & filename) {
        std::cout << "Saving view in : " << filename << " ... " << std::endl;

        core::helper::TreeElement::SPtr node = core::helper::TreeElement::create("Node");

        core::Context::getRootContext()->internalData().saveToXml(node);

        //Save context
        if (MainWindow::getBackend()) MainWindow::getBackend()->saveToXml(node);

        if (! core::helper::XmlLoader::save_document(node,filename))
        {
            std::cout << "WARNING : Failed to save view file ! "<<std::endl;
            return false;
        }

        std::cout << "View saving complete ! "<<std::endl;

        return true;
    }

private:
    core::helper::TreeElement::SPtr m_rootElement;
};


static SaveLoadViewImgui s_callback_imgui;

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    core::Context::getRootContext()->internalData().get_or_create<CustomGui>();
//    core::Context::getRootContext()->setSaveLoadCallback(&s_callback_imgui);
    MainWindow::addWindowBackendCallback(&s_callback_imgui);
}

}
