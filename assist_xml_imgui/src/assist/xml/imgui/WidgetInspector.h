//#pragma once

//#include <assist/visual/custom_gui/CustomGUIFactory.h>
//#include <assist/xml/XMLFactory.h>

//namespace assist::visual::WidgetInspector {

//void load(WidgetInspector * inspector, TreeElement::SPtr loadedInternalData) override {
//    BaseCustomGUI::loadFromXml(loadedInternalData);

//    for (unsigned i=0;i<loadedInternalData->childs().size();i++) {
//        TreeElement::SPtr widget = loadedInternalData->childs()[i];

//        if (! widget->Attribute("owner")) {
//            std::cerr << "Cannot find attribute 'owner' in Widget " << std::endl;
//            continue;
//        }
//        std::string owner(widget->Attribute("owner"));

//        if (! widget->Attribute("name")) {
//            std::cerr << "Cannot find attribute 'name' in Widget " << std::endl;
//            continue;
//        }
//        std::string name(widget->Attribute("name"));

//        float height = 100;
//        if (widget->Attribute("height")) {
//            std::stringstream ss(widget->Attribute("height"));
//            ss >> height;
//        }

//        bool show = true;
//        if (widget->Attribute("show")) {
//            std::stringstream ss(widget->Attribute("show"));
//            ss >> show;
//        }

//        if (widget->Value() == "TaskParam") {
//            auto taskNode = core::Context::getRootContext()->getTask(owner).lock();
//            if (taskNode == NULL) {
//                std::cerr << "Cannot find task with name " << owner << std::endl;
//                continue;
//            }
//            auto p = taskNode->getParam(name).lock();
//            if (p == NULL) {
//                std::cerr << "Cannot find task param with name " << name << std::endl;
//                continue;
//            }
//            WidgetInspectorInfo info;
//            info.m_data = p;
//            info.m_name = name;
//            info.m_owner_name = taskNode->getName();
//            info.m_type = "TaskParam";
//            info.m_height = height;
//            info.m_show = show;
//            info.m_widget = WidgetFactory::getFactory()->create(p);
//            m_widgets.push_back(info);
//        } else if (widget->Value() == "TaskData") {
//            auto taskNode = core::Context::getRootContext()->getTask(owner).lock();
//            if (taskNode == NULL) {
//                std::cerr << "Cannot find task with ID " << owner << std::endl;
//                continue;
//            }
//            auto p = taskNode->getParam(name).lock();
//            if (p == NULL) {
//                std::cerr << "Cannot find task param with name " << name << std::endl;
//                continue;
//            }
//            WidgetInspectorInfo info;
//            info.m_data = p;
//            info.m_name = name;
//            info.m_owner_name = taskNode->getName();
//            info.m_type = "TaskData";
//            info.m_height = height;
//            info.m_show = show;
//            info.m_widget = WidgetFactory::getFactory()->create(p);
//            m_widgets.push_back(info);
//        } else if (widget->Value() == "DataValue") {
//            auto dataNode = core::Context::getRootContext()->getData(owner).lock();
//            if (dataNode == NULL) {
//                std::cerr << "Cannot find task with ID " << owner << std::endl;
//                continue;
//            }
//            WidgetInspectorInfo info;
//            info.m_data = dataNode;
//            info.m_name = name;
//            info.m_owner_name = dataNode->getName();
//            info.m_type = "DataValue";
//            info.m_height = height;
//            info.m_show = show;
//            info.m_widget = WidgetFactory::getFactory()->create(dataNode);
//            m_widgets.push_back(info);
//        } else if (widget->Value() == "DataParam") {
//            auto dataNode = core::Context::getRootContext()->getData(owner).lock();
//            if (dataNode == NULL) {
//                std::cerr << "Cannot find task with ID " << owner << std::endl;
//                continue;
//            }
//            auto p = dataNode->getParam(name).lock();
//            if (p == NULL) {
//                std::cerr << "Cannot find task param with name " << name << std::endl;
//                continue;
//            }

//            WidgetInspectorInfo info;
//            info.m_data = p;
//            info.m_name = name;
//            info.m_owner_name = dataNode->getName();
//            info.m_type = "DataParam";
//            info.m_height = height;
//            info.m_show = show;
//            info.m_widget = WidgetFactory::getFactory()->create(p);
//            m_widgets.push_back(info);
//        } else {
//            std::cerr << "Cannot load widget with value " << widget->Value() << std::endl;
//        }
//    }
//}

//void save(WidgetInspector * inspector, TreeElement::SPtr currXmlElem) override {
//    BaseCustomGUI::saveToXml(currXmlElem);

//    for (unsigned i=0;i<m_widgets.size();i++) {
//        TreeElement::SPtr widget = TreeElement::create(m_widgets[i].m_type);
//        widget->setAttribute("height",m_widgets[i].m_height);
//        widget->setAttribute("owner",m_widgets[i].m_owner_name);
//        widget->setAttribute("name",m_widgets[i].m_name);
//        widget->setAttribute("show",m_widgets[i].m_show);
//        currXmlElem->insertEndChild(widget);
//    }

//}


//int widgetinspector = xml::XMLFactory::add<WidgetInspector>(save, load);


//}
