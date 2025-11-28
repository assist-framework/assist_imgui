#pragma once

#include <memory>
#include <iostream>
#include <set>
#include <vector>
#include <typeinfo>
#include <type_traits>
#include <functional>

#include <assist/core/factory/TreeFactory.h>

namespace assist::visual {

struct TreeViewFactoryTag{};
struct ActionMenuFactoryTag{};
struct TabViewFactoryTag{};

// Factory pour le SAVE de n’importe quel type T
using TreeViewFactory = assist::core::TreeFactory<
    TreeViewFactoryTag,    // Tag unique
    void                 // RETURN
>;

// Factory pour le LOAD de n’importe quel type T
using ActionMenuFactory = assist::core::TreeFactory<
    ActionMenuFactoryTag,    // Tag unique
    void                 // RETURN
>;

// Factory pour le LOAD de n’importe quel type T
using TabViewFactory = assist::core::TreeFactory<
    TabViewFactoryTag,    // Tag unique
    void                 // RETURN
>;

}
