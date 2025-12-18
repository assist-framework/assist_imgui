#pragma once

#include <memory>
#include <map>
#include <functional>
#include <assist/core/model/Base.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/visual/imgui.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::gl {

class OpenGlViewer;
class GLMenu;

class BaseMenuGL {
    friend class GLMenu;
public:
    typedef std::shared_ptr<BaseMenuGL> SPtr;

    //during menu draw
    virtual void draw_menu() = 0;

    virtual const char * name() const = 0;

    virtual void init() {}

    virtual void pre_draw_gl( ) {}

    virtual void post_draw_gl() {}

    virtual std::string className() const { return core::helper::NameDecoder::decodeClassName(typeid(*this)); }

    OpenGlViewer * getGLViewer();

protected:
    GLMenu * m_menu;
};

class GLMenu {
public:

    GLMenu(OpenGlViewer * f);

    void draw_menu();

    void pre_draw_gl();

    void post_draw_gl();

    template<class T>
    static inline int addMenu(int id = typeid(T).hash_code()) {
        return addMenu(id,[](){ return BaseMenuGL::SPtr(new T()); });
    }

    inline OpenGlViewer * getGLViewer() { return m_frame; }

    const std::map<size_t,BaseMenuGL::SPtr> & getMenu() { return m_menu; }

private:
    std::map<size_t,BaseMenuGL::SPtr> m_menu;
    OpenGlViewer * m_frame;

    void ShowMenu();

    static int addMenu(size_t id, std::function<BaseMenuGL::SPtr()> f);

};


struct GLMainMenuTag {

    static void defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
        // not found in top-level children
        ImGui::Text("[GLMainMenuTag] : Cannot find handler for type %s",core::helper::NameDecoder::decodeFullName(runtime_type).c_str());
    }
};

// Factory pour le SAVE de n’importe quel type T
using GLMainMenuFactory = assist::core::TreeFactory<
    GLMainMenuTag,    // Tag unique
    void              // RETURN
>;


}
