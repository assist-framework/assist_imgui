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

struct TreeViewFactoryTag{
    static void defaultHandler(void * /*data*/, const std::type_info & /*runtime_type*/) {
        // not found in top-level children
        // std::cerr << "[TreeViewFactoryTag] : Cannot find handler for type "
        //           << core::helper::NameDecoder::decodeFullName(runtime_type)
        //           << std::endl;
    }
};

// struct ActionMenuFactoryTag{
//     static void defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
//         // not found in top-level children
//         std::cerr << "[ActionMenuFactoryTag] : Cannot find handler for type "
//                   << core::helper::NameDecoder::decodeFullName(runtime_type)
//                   << std::endl;
//     }
// };

struct TabViewFactoryTag{

    static void defaultHandler(void * /*data*/, const std::type_info & runtime_type) {
        // not found in top-level children
        std::cerr << "[TabViewFactoryTag] : Cannot find handler for type "
                  << core::helper::NameDecoder::decodeFullName(runtime_type)
                  << std::endl;
    }
};

// Factory pour le SAVE de n’importe quel type T
using TreeViewFactory = assist::core::TreeFactory<
    TreeViewFactoryTag,    // Tag unique
    void                 // RETURN
>;

// // Factory pour le LOAD de n’importe quel type T
// using ActionMenuFactory = assist::core::TreeFactory<
//     ActionMenuFactoryTag,    // Tag unique
//     void                 // RETURN
// >;

// Factory pour le LOAD de n’importe quel type T
using TabViewFactory = assist::core::TreeFactory<
    TabViewFactoryTag,    // Tag unique
    void                 // RETURN
>;

}
