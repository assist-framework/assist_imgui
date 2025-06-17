#pragma once

#include <unordered_map>
#include <typeindex>
#include <functional>
#include <memory>
#include <iostream>
#include <assist/core/model/BaseData.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <cxxabi.h>

namespace assist::visual {

template <class DerivedFactory>
class FactoryBase {
public:

    typedef std::shared_ptr<FactoryBase> SPtr;
    typedef void (*Draw_Func )(void *);

    static FactoryBase * getRoot() {
        static FactoryBase *root = NULL;
        if (root == NULL)
            root = new FactoryBase();
        return root;
    }
    // get this factory type info
    const std::type_info& getType() const { return m_type; }

    template<class T>
    static int add(void (*draw_func )(T *)) {
        getRoot()->add(typeid(T),(Draw_Func) draw_func);
        return 0;
    }

    FactoryBase(const std::type_info & t,Draw_Func d)
    : m_type(t)
    , m_draw_func(d) {}

    const std::set<FactoryBase::SPtr>  & getChilds() {
        return m_childs;
    }

    std::string getTypeName() {
        return core::helper::NameDecoder::decodeClassName(m_type);
    }

    template<class T>
    static inline void draw(T * data) {
        const std::type_info & real_type = typeid(*data);
        void * real_data = core::helper::AbiCast::abi_dynamic_cast(data,typeid(T),real_type);
        draw(real_data,real_type);
    }

    template<class T>
    static inline void draw(std::shared_ptr<T> data) { draw(data.get()); }

    static inline void draw(void * data,const std::type_info & t) {
        for (auto it=getRoot()->m_childs.cbegin();it!=getRoot()->m_childs.cend();it++) {
            if ((*it)->canCast(t)) {
                (*it)->doDraw(data,t);
                return;
            }
        }

        std::cerr << "Cannot find draw function for type " << core::helper::NameDecoder::decodeFullName(t) << std::endl;
    }

private:
    const std::type_info & m_type;
    Draw_Func m_draw_func;
    std::set<FactoryBase::SPtr> m_childs;

    FactoryBase()
    : m_type(typeid(FactoryBase))
    , m_draw_func(nullptr) {}

    void add(const std::type_info & type, Draw_Func d) {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            FactoryBase::SPtr child = *it;
            if (canUpCast(type,child->getType())) {
                child->add(type,d);
                // return;
            }
        }

        if (this == this->getRoot()) insert_child(type,d);
        else if (canUpCast(type,getType())) insert_child(type,d);
    }

    void doDraw(void * data,const std::type_info & t) {
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if ((*it)->canCast(t)) {
                (*it)->doDraw(data,t);
                return;
            }
        }

        void * data_cast = core::helper::AbiCast::abi_dynamic_cast(data,t,m_type);
        if (!data_cast) {
            std::cerr << "[FactoryBase] Error cannot cast " << core::helper::NameDecoder::decodeFullName(t) << " to " << core::helper::NameDecoder::decodeFullName(m_type) << std::endl;
            return;
        }

        m_draw_func(data_cast);
    }

    void insert_child(const std::type_info & type, Draw_Func d) {
        //Add in current IOFactory
        FactoryBase::SPtr new_child(new FactoryBase(type,d));

        //test if child at current level are child of current type
        std::vector<FactoryBase::SPtr> toRemove;
        for (auto it=m_childs.cbegin();it!=m_childs.cend();it++) {
            if (canUpCast((*it)->getType(),type))
                toRemove.push_back(*it);
        }

        //if yes, add all the child to the current child and remove from the current level
        for (unsigned i=0;i<toRemove.size();i++) {
            new_child->m_childs.insert(toRemove[i]);
            m_childs.erase(toRemove[i]);
        }

        m_childs.insert(new_child);
    }

    bool canCast(const std::type_info & from) {
        return canUpCast(from,m_type);
    }

    static inline bool canUpCast(const std::type_info & from, const std::type_info & to) {
        return core::helper::AbiCast::can_UpCast(from,to);
    }

};

class TreeViewFactory : public FactoryBase<TreeViewFactory> {};
class ActionMenuFactory : public FactoryBase<ActionMenuFactory> {};
class TabViewFactory : public FactoryBase<TabViewFactory> {};

}
