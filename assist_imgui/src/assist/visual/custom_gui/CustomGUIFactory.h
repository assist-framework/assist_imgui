#pragma once

#include <map>
#include <memory>
#include <string>
#include <functional>
#include <assist/visual/custom_gui/BaseCustomGUI.h>

namespace assist::visual {

class BaseCustomGUI;

class CustomGUIFactory {
    friend class CustomGuiContainer;
public:

    class BaseCreator {
	public:
		typedef std::shared_ptr <BaseCreator> SPtr;

        virtual ~BaseCreator() {}

		virtual BaseCustomGUI* createCustomGUI() const = 0;
        virtual std::string getDescription() const = 0;
	};

	template<class GUI>
    class Creator : public BaseCreator {
	public:

		Creator()
		{}

        ~Creator() override {}

        BaseCustomGUI* createCustomGUI() const override {
			BaseCustomGUI * gui =  dynamic_cast<BaseCustomGUI*>(new GUI());
            gui->setDefaultName();
			return gui;
		}

        std::string getDescription() const override {
            return descriptionImpl<GUI>(0);
        }

    private:
        // Keep compatibility with GUI classes that historically exposed a
        // static getDescription(). New classes can override BaseCustomGUI::
        // description() instead. The fallback virtual method guarantees a
        // non-empty description for every GUI.
        template<class T>
        static auto descriptionImpl(int) -> decltype(T::getDescription(), std::string()) {
            return T::getDescription();
        }

        template<class T>
        static std::string descriptionImpl(...) {
            T gui;
            return gui.description();
        }
	};

    class ClassEntry {
	public:
        ClassEntry() {}

        ClassEntry(std::string className,std::string classNamespace, size_t typeHash, BaseCreator::SPtr creator,
                   std::function<bool()> externalLauncher = {}, std::string description = {})
		: m_className(className)
		, m_classNamespace(classNamespace)
		, m_typeHash(typeHash)
		, m_creator(creator)
        , m_externalLauncher(std::move(externalLauncher))
        , m_description(std::move(description))
        {}

        virtual ~ClassEntry() {}

		const std::string & getClassName() const { return m_className; }
		const std::string & getClassNamespace() const { return m_classNamespace; }
		const BaseCreator::SPtr & getCreator() const { return m_creator; }
		const std::size_t & getTypeInfo() const { return m_typeHash; }
        std::string getDescription() const {
            return !m_description.empty() ? m_description
                : m_creator ? m_creator->getDescription() : "No description provided";
        }
        bool isExternal() const { return static_cast<bool>(m_externalLauncher); }
        bool launchExternal() const { return m_externalLauncher && m_externalLauncher(); }

	private:
		std::string m_className;
		std::string m_classNamespace;
		size_t m_typeHash;
		BaseCreator::SPtr m_creator;
        std::function<bool()> m_externalLauncher;
        std::string m_description;

	};

	class RegisterClass
	{
	public:

        template<class GUI>
        static RegisterClass add(std::string typeName)
        {
            return addWithLauncher<GUI>(std::move(typeName), {});
        }

        // Keep an embedded creator for scene/view restoration while allowing
        // the GUI catalogue to launch an external native window directly.
        template<class GUI>
        static RegisterClass addWithLauncher(std::string /*typeName*/,
                                              std::function<bool()> launch)
        {
            std::string className = core::helper::NameDecoder::decodeClassName(typeid(GUI));
            std::string classNamespace = core::helper::NameDecoder::decodeNamespaceName(typeid(GUI));
            getFactory()->m_classEntry[className] = ClassEntry(
                className, classNamespace, typeid(GUI).hash_code(),
                BaseCreator::SPtr(new Creator<GUI>()), std::move(launch));
//			getFactory()->m_keys.push_back(className);
            return RegisterClass();
        }

        static RegisterClass addExternal(std::string name, std::function<bool()> launch,
                                         std::string description = {})
        {
            getFactory()->m_classEntry[name] = ClassEntry(
                name, "", 0, {}, std::move(launch), std::move(description));
            return RegisterClass();
        }

		operator int()
		{ return 0; }
	};



//	static const std::vector <std::string> &getRegisteredKeys()
//	{
//		return getFactory()->m_keys;
//	}

	static const std::map <std::string, ClassEntry > &getEntries()
	{
		return getFactory()->m_classEntry;
	}

	static CustomGUIFactory *getFactory();

private:

	std::map <std::string, ClassEntry > m_classEntry;
//	std::vector <std::string> m_keys;

    CustomGUIFactory() {}
};

}
