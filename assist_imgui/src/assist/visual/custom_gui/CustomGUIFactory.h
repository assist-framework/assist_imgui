#pragma once

#include <map>
#include <vector>
#include <memory>
#include <assist/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual
{

class BaseCustomGUI;

class CustomGUIFactory
{
public:

	class BaseCreator
	{
	public:
		typedef std::shared_ptr <BaseCreator> SPtr;

		virtual BaseCustomGUI* createCustomGUI() const = 0;
	};

	template<class GUI>
	class Creator : public BaseCreator
	{
	public:

		Creator()
		{}

        virtual BaseCustomGUI* createCustomGUI() const override {
			BaseCustomGUI * gui =  dynamic_cast<BaseCustomGUI*>(new GUI());
            gui->setDefaultName();
			return gui;
		}
	};

	class ClassEntry
	{
	public:
		ClassEntry() = default;

		ClassEntry(std::string className,std::string classNamespace, size_t typeHash, BaseCreator::SPtr creator)
		: m_className(className)
		, m_classNamespace(classNamespace)
		, m_typeHash(typeHash)
		, m_creator(creator)
		{
//		 	m_typeInfo = typeInfo;
        }

		const std::string & getClassName() const { return m_className; }
		const std::string & getClassNamespace() const { return m_classNamespace; }
		const BaseCreator::SPtr & getCreator() const { return m_creator; }
		const std::size_t & getTypeInfo() const { return m_typeHash; }

	private:
		std::string m_className;
		std::string m_classNamespace;
		size_t m_typeHash;
		BaseCreator::SPtr m_creator;

	};

	class RegisterClass
	{
	public:

		template<class GUI>
        static RegisterClass add(std::string /*typeName*/)
		{
			std::string className = core::helper::NameDecoder::decodeClassName(typeid(GUI));
			std::string classNamespace = core::helper::NameDecoder::decodeNamespaceName(typeid(GUI));
			getFactory()->m_classEntry[className] = ClassEntry(className,classNamespace,typeid(GUI).hash_code(),BaseCreator::SPtr(new Creator<GUI>()));
			getFactory()->m_keys.push_back(className);
			return RegisterClass();
		}

		operator int()
		{ return 0; }
	};

    static BaseCustomGUI* createCustomGUI(const std::string & cam_type,const std::map<std::string,std::string> & params = std::map<std::string,std::string>())
    {
		auto it = getFactory()->m_classEntry.find(cam_type);
		if (it == getFactory()->m_classEntry.end())
		{
			std::cerr << "Cannot create GUI of type " << cam_type << " is not registered in the GUI factory !!! "
					  << std::endl;
			return NULL;
		}
        auto res = it->second.getCreator()->createCustomGUI();
        for (auto it=params.cbegin();it!=params.cend();it++) {
            res->setAttribute(it->first.c_str(),it->second.c_str());
        }

        BaseCustomGUI::addCustomGui(BaseCustomGUI::SPtr(res));

        return res;
	}

	static const std::vector <std::string> &getRegisteredKeys()
	{
		return getFactory()->m_keys;
	}

	static const std::map <std::string, ClassEntry > &getEntries()
	{
		return getFactory()->m_classEntry;
	}

	static CustomGUIFactory *getFactory();

private:

	std::map <std::string, ClassEntry > m_classEntry;
	std::vector <std::string> m_keys;

    CustomGUIFactory() {}
};

}
