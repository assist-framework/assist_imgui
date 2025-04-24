#pragma once

#include <memory>
#include <map>
#include <functional>
#include <assist/core/model/Base.h>
#include <assist/core/model/links/DataLinks.h>

namespace assist::gl {

class GLRenderingFrame;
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

    GLRenderingFrame * getGLRenderingFrame();

protected:
    GLMenu * m_menu;
};

class GLMenu {
public:

    GLMenu(GLRenderingFrame * f);

    void draw_menu();

    void pre_draw_gl();

    void post_draw_gl();

    template<class T>
    static inline int addMenu(int id = typeid(T).hash_code()) {
        return addMenu(id,[](){ return BaseMenuGL::SPtr(new T()); });
    }

    inline GLRenderingFrame * getGLRenderingFrame() { return m_frame; }

private:
    float m_menuWidth, m_rightPaneWidth;
    std::map<size_t,BaseMenuGL::SPtr> m_menu;
    GLRenderingFrame * m_frame;

    void ShowMenu();

    static int addMenu(size_t id, std::function<BaseMenuGL::SPtr()> f);

};

}
