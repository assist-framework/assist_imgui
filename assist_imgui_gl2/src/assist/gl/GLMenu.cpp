#include <assist/gl/GLMenu.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>

namespace assist::gl {

static std::map<size_t,std::function<BaseMenuGL::SPtr()> > s_menu_creator;


GLRenderingFrame * BaseMenuGL::getGLRenderingFrame() {
    return m_menu->getGLRenderingFrame();
}

int GLMenu::addMenu(size_t id, std::function<BaseMenuGL::SPtr()> f) {
    s_menu_creator[id] = f;
    return s_menu_creator.size();
}

GLMenu::GLMenu(GLRenderingFrame *f)
: m_menuWidth(200.0)
, m_shareLoad(NULL)
, m_frame(f)
{}

void GLMenu::draw_menu() {
    //sync menu with factory
    for (auto it=s_menu_creator.cbegin();it!=s_menu_creator.cend();it++) {
        auto menu = m_menu.find(it->first);
        if (menu == m_menu.cend()) {
            auto menu = it->second();
            menu->m_menu = this;
            menu->init();
            initFromXml(menu.get());
            m_menu[it->first] = menu;
        }
    }


    m_rightPaneWidth = ImGui::GetWindowWidth()-100-m_menuWidth;
    visual::Splitter("##Splitter", true, 4.0f, &m_menuWidth, &m_rightPaneWidth, MINIMUM_SPLITTER_WIDTH, MINIMUM_SPLITTER_WIDTH);

    ImGui::BeginChild("Selection", ImVec2(m_menuWidth, 0), false);
    if (m_menuWidth>MINIMUM_SPLITTER_WIDTH) ShowMenu();

    ImGui::EndChild();

    ImGui::SameLine();
}

void GLMenu::pre_draw_gl() {
    for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
        it->second->pre_draw_gl();
    }
}

void GLMenu::post_draw_gl() {
    for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
        it->second->post_draw_gl();
    }
}


void GLMenu::ShowMenu() {
    ImGui::BeginTabBar("GLViewMenuBar",ImGuiTabBarFlags_Reorderable);
    for (auto it=m_menu.cbegin();it!=m_menu.cend();it++) {
        if (ImGui::BeginTabItem(it->second->name())) {
            it->second->draw_menu();
            ImGui::EndTabItem();
        }
    }
    ImGui::EndTabBar();
}


}
