#pragma once

#include <memory>
#include <iostream>
#include <set>
#include <vector>
#include <typeinfo>
#include <type_traits>
#include <functional>

#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <cxxabi.h>

namespace assist::visual {

/**
 * @brief Generic factory that associates types with drawing functions.
 * It supports runtime polymorphism and a fallback handler when a type is not found.
 *
 * @tparam DerivedFactory The derived factory type
 * @tparam RETURN The return type of the draw functions (can be void)
 */
template <class DerivedFactory, class RETURN>
class FactoryBase {
public:
    using SPtr = std::shared_ptr<FactoryBase>;
    using Draw_Func = RETURN(*)(void*);
    using DefaultHandler = std::function<RETURN(void*, const std::type_info&)>;

    /**
     * @brief Get the root factory singleton
     */
    static FactoryBase* getRoot() {
        static FactoryBase* root = nullptr;
        if (!root)
            root = new FactoryBase();
        return root;
    }

    /**
     * @brief Return the type represented by this factory node
     */
    const std::type_info& getType() const { return m_type; }

    /**
     * @brief Register a drawing function for a specific type T
     */
    template <class T>
    static int add(void (*draw_func)(T*)) {
        getRoot()->add(typeid(T), reinterpret_cast<Draw_Func>(draw_func));
        return 0;
    }

    /**
     * @brief Set the default handler called when no draw function is found
     */
    static void setDefaultHandler(DefaultHandler handler) {
        getRoot()->m_defaultHandler = std::move(handler);
    }

    FactoryBase(const std::type_info& t, Draw_Func d)
        : m_type(t), m_draw_func(d) {}

    /**
     * @brief Get the list of child factories (subtypes)
     */
    const std::set<FactoryBase::SPtr>& getChilds() {
        return m_childs;
    }

    /**
     * @brief Get the demangled type name as string
     */
    std::string getTypeName() {
        return core::helper::NameDecoder::decodeClassName(m_type);
    }

    /**
     * @brief Call the draw function for a given object of type T*
     */
    template <class T>
    static inline RETURN draw(T* data) {
        const std::type_info& real_type = typeid(*data);
        void* real_data = core::helper::AbiCast::abi_dynamic_cast(data, typeid(T), real_type);

        if constexpr (std::is_void_v<RETURN>) {
            draw(real_data, real_type);
        } else {
            return draw(real_data, real_type);
        }
    }

    /**
     * @brief Call the draw function for a shared_ptr<T>
     */
    template <class T>
    static inline RETURN draw(std::shared_ptr<T> data) {
        if constexpr (std::is_void_v<RETURN>) {
            draw(data.get());
        } else {
            return draw(data.get());
        }
    }

    /**
     * @brief Call the draw function by type_info and raw pointer
     */
    static inline RETURN draw(void* data, const std::type_info& t) {
        for (const auto& child : getRoot()->m_childs) {
            if (child->canCast(t)) {
                child->doDraw(data, t);

                if constexpr (!std::is_void_v<RETURN>) {
                    return RETURN(); // Or let draw return a value if needed
                } else {
                    return;
                }
            }
        }

        std::cerr << "Cannot find draw function for type "
                  << core::helper::NameDecoder::decodeFullName(t)
                  << std::endl;

        if (getRoot()->m_defaultHandler) {
            if constexpr (std::is_void_v<RETURN>) {
                getRoot()->m_defaultHandler(data, t);
            } else {
                return getRoot()->m_defaultHandler(data, t);
            }
        }

        if constexpr (!std::is_void_v<RETURN>) {
            return RETURN(); // fallback value
        }
    }

private:
    const std::type_info& m_type;
    Draw_Func m_draw_func;
    std::set<FactoryBase::SPtr> m_childs;
    DefaultHandler m_defaultHandler = nullptr;

    /**
     * @brief Constructor for the root factory
     */
    FactoryBase()
        : m_type(typeid(FactoryBase)), m_draw_func(nullptr) {}

    /**
     * @brief Register a draw function associated with a type
     */
    void add(const std::type_info& type, Draw_Func d) {
        for (const auto& child : m_childs) {
            if (canUpCast(type, child->getType())) {
                child->add(type, d);
                return;
            }
        }

        if (this == this->getRoot()) insert_child(type, d);
        else if (canUpCast(type, getType())) insert_child(type, d);
    }

    /**
     * @brief Internal function to dispatch the draw call
     */
    void doDraw(void* data, const std::type_info& t) {
        for (const auto& child : m_childs) {
            if (child->canCast(t)) {
                child->doDraw(data, t);
                return;
            }
        }

        void* data_cast = core::helper::AbiCast::abi_dynamic_cast(data, t, m_type);
        if (!data_cast) {
            std::cerr << "[FactoryBase] Error: cannot cast "
                      << core::helper::NameDecoder::decodeFullName(t)
                      << " to "
                      << core::helper::NameDecoder::decodeFullName(m_type)
                      << std::endl;
            return;
        }

        m_draw_func(data_cast);
    }

    /**
     * @brief Create and insert a new child node in the hierarchy
     */
    void insert_child(const std::type_info& type, Draw_Func d) {
        SPtr new_child = std::make_shared<FactoryBase>(type, d);

        std::vector<SPtr> toRemove;
        for (const auto& child : m_childs) {
            if (canUpCast(child->getType(), type))
                toRemove.push_back(child);
        }

        for (const auto& rm : toRemove) {
            new_child->m_childs.insert(rm);
            m_childs.erase(rm);
        }

        m_childs.insert(new_child);
    }

    /**
     * @brief Check if the input type can be cast to this factory's type
     */
    bool canCast(const std::type_info& from) {
        return canUpCast(from, m_type);
    }

    /**
     * @brief Check if type `from` can be upcasted to type `to`
     */
    static inline bool canUpCast(const std::type_info& from, const std::type_info& to) {
        return core::helper::AbiCast::can_UpCast(from, to);
    }
};

// === Specializations for concrete factories ===

class TreeViewFactory   : public FactoryBase<TreeViewFactory, void> {};
class ActionMenuFactory : public FactoryBase<ActionMenuFactory, void> {};
class TabViewFactory    : public FactoryBase<TabViewFactory, void> {};

} // namespace assist::visual
