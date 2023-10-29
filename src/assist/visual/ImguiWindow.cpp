#include <assist/visual/ImguiWindow.h>
#include <assist/visual/imgui.h>

namespace assist::visual {

static ImFontAtlas s_shared_font_atlas;

ImFontAtlas * ImguiWindow::getGlobalFont() {
    return &s_shared_font_atlas;
}

}
