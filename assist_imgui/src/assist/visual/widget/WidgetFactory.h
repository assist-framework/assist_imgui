#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <typeinfo>
#include <map>
#include <memory>
#include <algorithm>
#include <assist/core/model/Base.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/core/model/links/DataLinks.h>
#include <assist/core/factory/TreeFactory.h>

namespace assist::visual {

struct WidgetFactoryTag{

    using WidgetCreator = visual::BaseWidget* (*)(core::Base*);

    static visual::BaseWidget* defaultWidgetCreator(core::Base* o) {
        if (auto data = dynamic_cast<core::BaseData*>(o)) return new GenericDataWidget(data);
        return NULL;
    }

    static WidgetCreator defaultHandler(void * , const std::type_info & ) {
        return &defaultWidgetCreator;
    }


    // Factory pour le SAVE de n’importe quel type T
    class Factory : public assist::core::TreeFactory<
        WidgetFactoryTag,    // Tag unique
        WidgetCreator        // RETURN
    > {
    public:

        class RegisterWidget {
        public:

            RegisterWidget() {}

            template<class T,class WIDGET>
            static visual::BaseWidget* create_widget(core::Base* d) {
                return new WIDGET(d);
            }

            template<class T,class WIDGET>
            static WidgetCreator widget_functor(T*) {
                return &create_widget<T,WIDGET>;
            }

            template<class WIDGET>
            RegisterWidget add() {
                typedef typename WIDGET::DATA_WIDGET DATA_WIDGET;
                Factory::add<DATA_WIDGET>(&widget_functor<DATA_WIDGET,WIDGET>);
                return RegisterWidget();
            }

            operator int() { return 0; }
        };


    };

};

using WidgetFactory=WidgetFactoryTag::Factory;

// Keep widgets in the host window/draw-list. In the node editor this is
// essential: BeginChild() creates a separate ImGui window whose geometry lives
// in screen space and therefore no longer follows the node-editor canvas
// transform. The active clip rectangle is enough to recover the finite viewport
// selected by FrameNode::drawInlineWidget() without introducing a second
// coordinate system.
class BoundedWidget final : public BaseWidget {
public:
    explicit BoundedWidget(BaseWidget* inner)
        : m_inner(inner) {}

private:
    void draw(float width, float height) override {
        if (!m_inner) return;

        const ImVec2 available = ImGui::GetContentRegionAvail();
        float boundedWidth = width > 0.0f ? width : available.x;
        float boundedHeight = height > 0.0f ? height : available.y;
        // Auto-resizing child windows may report no remaining Y space while
        // ImGui is still measuring their contents. A zero height is therefore
        // a request for the widget's intrinsic size, not a one-pixel viewport.
        // Node Editor's explicitly sized widgets still use their supplied Y.
        const bool intrinsicHeight = boundedHeight <= 0.0f;

        // A host may deliberately install an empty clip rectangle to suppress a
        // legacy rendering pass while keeping its layout call path intact. In
        // that case it is critical to return *before* the wrapped widget submits
        // any ImGui item: clipped items still update CursorMaxPos/content bounds
        // and used to make DataNodes grow frame after frame even though the old
        // preview was no longer visible.
        if (ImDrawList* drawList = ImGui::GetWindowDrawList()) {
            const ImVec2 cursor = ImGui::GetCursorScreenPos();
            const ImVec2 clipMin = drawList->GetClipRectMin();
            const ImVec2 clipMax = drawList->GetClipRectMax();
            const float clipWidth = clipMax.x - std::max(cursor.x, clipMin.x);
            const float clipHeight = clipMax.y - std::max(cursor.y, clipMin.y);
            if (clipWidth <= 0.0f || clipHeight <= 0.0f)
                return;

            boundedWidth = std::min(boundedWidth, clipWidth);
            if (!intrinsicHeight)
                boundedHeight = std::min(boundedHeight, clipHeight);
        }

        boundedWidth = std::max(1.0f, boundedWidth);
        // Passing zero lets multiline text, image and custom widgets choose
        // their natural height. The existing draw-list clip is still enforced.
        boundedHeight = intrinsicHeight ? 0.0f : std::max(1.0f, boundedHeight);

        ImGui::PushID(this);
        ImGui::PushItemWidth(std::max(1.0f, boundedWidth - 8.0f));
        m_inner->drawInRegion(boundedWidth, boundedHeight);
        ImGui::PopItemWidth();
        ImGui::PopID();
    }

    std::unique_ptr<BaseWidget> m_inner;
};

inline visual::BaseWidget * get_widget(core::InternalDataOwner * d) {
    if (auto w = d->internalData().get<visual::BaseWidget>()) return w;

    auto widget_func = visual::WidgetFactory::invoke(d);
    if (widget_func==NULL) return NULL;

    std::unique_ptr<visual::BaseWidget> widget(widget_func(d));
    if (!widget) return NULL;

    // The wrapper only constrains the host-provided viewport; it deliberately
    // does not create an ImGui child window or alter the node editor transform.
    auto bounded = new BoundedWidget(widget.release());
    d->internalData().set<visual::BaseWidget>(bounded);
    return bounded;
}

template<class T>
inline visual::BaseWidget * get_widget(std::shared_ptr<T> d) { return get_widget(d.get()); }


}
