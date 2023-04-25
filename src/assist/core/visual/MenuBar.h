#pragma once

#include <memory>

#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>

#include <assist/core/model/Base.h>

#include <assist/core/visual/FlowView.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/core/helper/PluginRepository.h>
#include <assist/core/visual/ImGuiWindow.h>
#include <assist/core/helper/XmlLoader.h>
#include <assist/core/helper/FileRepository.h>
#include <assist/core/helper/AdvancedTimer.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/core/visual/lib/imfilebrowser.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/visual/ImExternalWindow.h>
#include <assist/core/helper/Scheduler.h>

namespace assist::visual {



class MenuBar : public GuiItem {
public:

    MenuBar() {
        m_showInternalData = false;
        m_showStyleEditor = false;
        m_GUIObjectCreation = false;
        m_newObject = NULL;
		m_openFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
		m_pluginFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
		m_saveAsFileDialog = ImGui::FileBrowser(ImGuiFileBrowserFlags_EnterNewFilename);
    }

    void ShowStyleEditor(FlowView * /*fw*/) {
//        if (!ImGui::Begin("Style", &m_showStyleEditor))
//        {
//            ImGui::End();
//            return;
//        }
//
//        auto& editorStyle = ed::GetStyle();
//        ImGui::TextUnformatted("Values");
//
//        if (ImGui::Button("Reset to defaults"))
//            editorStyle = ed::Style();
//
//        ImGui::Spacing();
//        ImGui::DragFloat("Alpha", &fw->getAlpha(), 0.01f, 0.0f, 1.0f);
//        ImGui::DragFloat("Resize Padding", &fw->getResizePadding(), 0.1f, 0.0f, 40.0f);
//        ImGui::DragFloat4("Node Padding", &editorStyle.NodePadding.x, 0.1f, 0.0f, 40.0f);
//        ImGui::DragFloat("Node Rounding", &editorStyle.NodeRounding, 0.1f, 0.0f, 40.0f);
//        ImGui::DragFloat("Node Border Width", &editorStyle.NodeBorderWidth, 0.1f, 0.0f, 15.0f);
//        ImGui::DragFloat("Hovered Node Border Width", &editorStyle.HoveredNodeBorderWidth, 0.1f, 0.0f, 15.0f);
//        ImGui::DragFloat("Selected Node Border Width", &editorStyle.SelectedNodeBorderWidth, 0.1f, 0.0f, 15.0f);
//        ImGui::DragFloat("Pin Rounding", &editorStyle.PinRounding, 0.1f, 0.0f, 40.0f);
//        ImGui::DragFloat("Pin Border Width", &editorStyle.PinBorderWidth, 0.1f, 0.0f, 15.0f);
//        ImGui::DragFloat("Link Strength", &editorStyle.LinkStrength, 1.0f, 0.0f, 500.0f);
//        //ImVec2  SourceDirection;
//        //ImVec2  TargetDirection;
//        ImGui::DragFloat("Scroll Duration", &editorStyle.ScrollDuration, 0.001f, 0.0f, 2.0f);
//        ImGui::DragFloat("Flow Marker Distance", &editorStyle.FlowMarkerDistance, 1.0f, 1.0f, 200.0f);
//        ImGui::DragFloat("Flow Speed", &editorStyle.FlowSpeed, 1.0f, 1.0f, 2000.0f);
//        ImGui::DragFloat("Flow Duration", &editorStyle.FlowDuration, 0.001f, 0.0f, 5.0f);
//        //ImVec2  PivotAlignment;
//        //ImVec2  PivotSize;
//        //ImVec2  PivotScale;
//        //float   PinCorners;
//        //float   PinRadius;
//        //float   PinArrowSize;
//        //float   PinArrowWidth;
//        ImGui::DragFloat("Group Rounding", &editorStyle.GroupRounding, 0.1f, 0.0f, 40.0f);
//        ImGui::DragFloat("Group Border Width", &editorStyle.GroupBorderWidth, 0.1f, 0.0f, 15.0f);
//
//        ImGui::Separator();
//
////        static ImGuiTextFilter filter;
////        filter.Draw("", 0);
//
//        ImGui::Spacing();
//
//        ImGui::PushItemWidth(-160);
//        for (int i = 0; i < ed::StyleColor_Count; ++i)
//        {
//            auto name = ed::GetStyleColorName((ed::StyleColor)i);
////            if (!filter.PassFilter(name))
////                continue;
//
//            ImGui::ColorEdit4(name, &editorStyle.Colors[i].x);
//        }
//        ImGui::PopItemWidth();
//
//        ImGui::End();
    }

    inline void doOpen(FlowView * /*fw*/) {
		m_openFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
		m_openFileDialog.SetTitle("Open assist file");
		m_openFileDialog.SetTypeFilters({ ".flow" });
		if(!m_openFileDialog.IsOpened())
			m_openFileDialog.Open();
		// (optional) set browser properties

    }

    void doLoadPlugin() {

		m_pluginFileDialog.SetPwd(assist::core::helper::PluginRepository::getPluginDirPath());

		// (optional) set browser properties
		m_pluginFileDialog.SetTitle("Open assist library");
		m_pluginFileDialog.SetTypeFilters({ ".so" });
		if(!m_pluginFileDialog.IsOpened())
			m_pluginFileDialog.Open();
    }

    void doSave(std::string scene, FlowView * fw) {
        if (core::helper::XmlLoader::saveXML(scene,fw->getContext())) {
			core::helper::XmlLoader::saveView(scene + std::string(".view"),fw->getContext());
//            fw->save(scene);
        }
    }

    void doSaveAs(FlowView * /*fw*/) {
		m_saveAsFileDialog.SetPwd(assist::core::helper::FileRepository::getScenePath());
//		fileDialog.
		m_saveAsFileDialog.SetTitle("Save assist file");
		m_saveAsFileDialog.SetTypeFilters({ ".flow" });
		if(!m_saveAsFileDialog.IsOpened())
			m_saveAsFileDialog.Open();

		// (optional) set browser properties

    }



    virtual void draw(FlowView * fw) override {
//        ImGuiIO& io = ImGui::GetIO();

        m_openFileDialog.Display();
        m_pluginFileDialog.Display();
        m_saveAsFileDialog.Display();

		if(m_openFileDialog.HasSelected())
		{
			fw->load(m_openFileDialog.GetSelected().string());
			m_openFileDialog.ClearSelected();
			m_openFileDialog.Close();

		}
		if(m_pluginFileDialog.HasSelected())
		{
			std::cout << "Loading lib : " << m_pluginFileDialog.GetSelected().string() << " ..."<< std::endl;
			core::helper::PluginRepository::load_plugin(m_pluginFileDialog.GetSelected().string());
			m_pluginFileDialog.ClearSelected();
			m_pluginFileDialog.Close();
		}
		if(m_saveAsFileDialog.HasSelected())
		{
			doSave(m_saveAsFileDialog.GetSelected().string(),fw);
			m_saveAsFileDialog.ClearSelected();
			m_saveAsFileDialog.Close();
		}

        if (ImGui::BeginMainMenuBar())
		{
			if (ImGui::BeginMenu("File"))
			{
				if (ImGui::MenuItem("Open"))
				{
					doOpen(fw);
				}

				std::string scene = assist::core::helper::FileRepository::getScenePath();
				if (!scene.empty())
				{
					if (ImGui::MenuItem("Save"))
					{
						doSave(scene, fw);
					}
				}

				if (ImGui::MenuItem("Save as"))
				{
					doSaveAs(fw);
				}

				ImGui::EndMenu();
			}


			if (ImGui::BeginMenu("Plugins"))
			{
				if (ImGui::MenuItem("load..."))
				{
					doLoadPlugin();
				}

				std::set<std::string> plugins;
				core::helper::PluginRepository::getLoadedPlugins(plugins);
				for (auto it = plugins.cbegin(); it != plugins.cend(); it++)
				{
					ImGui::MenuItem((*it).c_str());
				}

                std::set<std::string> auto_loaded;
                core::helper::PluginRepository::getAutoLoadedPlugins(auto_loaded);
                if (! auto_loaded.empty()) {
                    if (ImGui::BeginMenu("autoload")) {
                        for (auto it = auto_loaded.cbegin(); it != auto_loaded.cend(); it++)
                        {
                            ImGui::MenuItem((*it).c_str());
                        }

                        ImGui::EndMenu();
                    }
                }

				ImGui::EndMenu();
			}

			if (ImGui::BeginMenu("GUI Tabs"))
			{

				auto fact = CustomGUIFactory::getEntries();
				for (auto obj : CustomGuiContext::getGUIContext()->getGuiItems())
				{
					if(ImGui::BeginMenu(obj->getName().c_str()))
					{
						if(ImGui::BeginMenu("Draw to"))
						{
							for(auto GUI : fw->getGuiItems())
							{
								if(ImGui::MenuItem(GUI->getName().c_str()))
								{
									GUI->drawGUI(obj);
								}
							}

                            if(ImGui::MenuItem("External...")) {
                                assist::core::helper::Scheduler::executeLater([=] {
                                    auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImExternalMainWindow>(obj->getName().c_str(), false, 25, fw, obj);
                                    if (window_glfw==NULL) std::cerr << "Cannot create external glfw window" << std::endl;
                                });
                            }

							ImGui::EndMenu();
						}
						if(ImGui::MenuItem("Parameters"))
						{
							fw->addPopUp(new TemporaryPopUp(std::bind([obj](){
                                if(CustomGuiContext::getGUIContext()->getGuiItems().find(obj) != CustomGuiContext::getGUIContext()->getGuiItems().cend())
                                {
                                    obj->parametrize();
                                    return true;
                                }
                                else
                                    return false;}), std::string(obj->getName()) + std::string(" parametrize")));
						}
						if(ImGui::MenuItem("Delete"))
						{
							for(auto GUI : fw->getGuiItems())
								GUI->delDrawnGUI(obj);
							core::helper::Scheduler::executeLater([obj](){CustomGuiContext::getGUIContext()->delGUI(obj);});
						}

						ImGui::EndMenu();
					}
				}
				ImGui::Separator();
				if(ImGui::MenuItem("Add new..."))
				{
                    unsigned id = 0;
                    m_GUIEntries.resize(CustomGUIFactory::getEntries().size());
                    for( auto el : CustomGUIFactory::getEntries() )
                    {
                        m_GUIEntries[id] = el.first;
                        ++id;
                    }
                    m_newObject = NULL;
                    m_GUIObjectCreation = true;
				}

				ImGui::EndMenu();
			}
			ImGui::EndMainMenuBar();
        }



        if(m_GUIObjectCreation)
            showGUIObjectCreation(fw);

        ImGui::SetCursorPosY(20);
//        ImGui::Text("FPS: %.2f (%.2gms)", io.Framerate, io.Framerate ? 1000.0f / io.Framerate : 0.0f);

    }


    void showGUIObjectCreation(FlowView* fw)
    {
        static bool showOnLeftPane = false;
        static bool showOnMainView = false;
        static bool showOnRightPane = false;
        static bool showPopUp = false;
        static unsigned selected = 0;


        if (!ImGui::Begin("GUI object creation", &m_GUIObjectCreation))
        {
            ImGui::End();
            return;
        }


        if(assist::visual::ImGuiMainWindow::WindowFrame::comboSelection(m_GUIEntries,selected,"Select GUI"))
        {
            m_newObject = CustomGUIFactory::getFactory()->createCustomGUI(m_GUIEntries[selected]);
        }
        if(m_newObject)
        {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::TextWrapped("Parametrize the object :");
            m_newObject->parametrize();
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::Checkbox("Left pane",&showOnLeftPane);
            ImGui::SameLine();
            ImGui::Checkbox("Main view",&showOnMainView);
            ImGui::SameLine();
            ImGui::Checkbox("Right pane",&showOnRightPane);
            ImGui::SameLine();
            ImGui::Checkbox("Pop up",&showPopUp);
            ImGui::SameLine();

            if(ImGui::Button("Add to context"))
            {
                CustomGuiContext::getGUIContext()->setGUI(m_newObject);
                if(showOnLeftPane)
                    core::Context::getRootContext()->internalData().get<LeftPane>()->drawGUI(m_newObject);
                if(showOnMainView)
                    core::Context::getRootContext()->internalData().get<MainView>()->drawGUI(m_newObject);
                if(showOnRightPane)
                    core::Context::getRootContext()->internalData().get<RightPane>()->drawGUI(m_newObject);
                if(showPopUp)
					core::Context::getRootContext()->internalData().get<PopUp>()->drawGUI(m_newObject);

                if (!showOnLeftPane && !showOnMainView && !showOnRightPane && !showPopUp) {
                    assist::core::helper::Scheduler::executeLater([=] {
                        auto window_glfw = assist::visual::MainWindow::create<assist::visual::ImExternalMainWindow>(m_newObject->getName().c_str(), false, 25, fw, m_newObject);
                        if (window_glfw==NULL) std::cerr << "Cannot create external glfw window" << std::endl;
                    });
                }

				m_GUIObjectCreation = false;
            }
        }
        ImGui::End();
    }

    void showInternalData(FlowView * fw) {
        if (!ImGui::Begin("Internal Data", &m_showInternalData)) {
            ImGui::End();
            return;
        }


		if (ImGui::TreeNode("Context"))
		{
			for (auto it=fw->getContext()->internalData().cbegin();it!=fw->getContext()->internalData().cend();it++)
			{
				core::InternalDataContainer::InternalDataWithParams* IDWP;
                if((IDWP = dynamic_cast<core::InternalDataContainer::InternalDataWithParams*>(it->second.get())))
                {
					if (ImGui::TreeNode(it->second->getName().c_str()))
					{
						for (auto it = IDWP->getParams().cbegin();
							 it != IDWP->getParams().cend(); it++)
						{
							auto params = *it;

							if (ImGui::TreeNode(params->getName().c_str()))
							{
								auto data = params->internalData().get<WidgetData>();

								if (data == NULL)
								{
									auto new_data = WidgetFactory::getFactory()->create(params);
									params->internalData().set<WidgetData>(new_data);
									data = new_data;
								}

								data->draw(-1, -1);

								ImGui::TreePop();
							}
						}

						ImGui::TreePop();
					}

				}
				else
					ImGui::TextUnformatted(it->second->getName().c_str());
			}
			ImGui::TreePop();
		}

        for (auto it=fw->getContext()->getData().cbegin();it!=fw->getContext()->getData().cend();it++)
		{
			core::BaseDataNode * node = *it;

            if (ImGui::TreeNode(node->getName().c_str()))
			{
				for (auto it=node->internalData().cbegin();it!=node->internalData().cend();it++)
				{
					core::InternalDataContainer::InternalDataWithParams* IDWP;
                    if ((IDWP = dynamic_cast<core::InternalDataContainer::InternalDataWithParams*>(it->second.get())))
					{
						if (ImGui::TreeNode(it->second->getName().c_str()))
						{
							for (auto it = IDWP->getParams().cbegin();
								 it != IDWP->getParams().cend(); it++)
							{
								auto params = *it;

								if (ImGui::TreeNode(params->getName().c_str()))
								{
									auto data = params->internalData().get<WidgetData>();

									if (data == NULL)
									{
										auto new_data = WidgetFactory::getFactory()->create(params);
										params->internalData().set<WidgetData>(new_data);
										data = new_data;
									}

									data->draw(-1, -1);

									ImGui::TreePop();
								}
							}
							ImGui::TreePop();

						}

					}
					else
						ImGui::TextUnformatted(it->second->getName().c_str());

                }
                ImGui::TreePop();
            }
        }

        for (auto it=fw->getContext()->getTasks().cbegin();it!=fw->getContext()->getTasks().cend();it++) {
			core::TaskNode * node = *it;

            if (ImGui::TreeNode(node->getName().c_str())) {
				for (auto it=node->internalData().cbegin();it!=node->internalData().cend();it++) {
					ImGui::TextUnformatted(it->second->getName().c_str());
				}
                ImGui::TreePop();
            }
        }

        ImGui::End();
    }

private:
    bool m_showStyleEditor;
    bool m_showInternalData;
    bool m_GUIObjectCreation;

    std::vector<std::string > m_GUIEntries;

    // create a file browser instance
    ImGui::FileBrowser m_openFileDialog;
    ImGui::FileBrowser m_pluginFileDialog;
    ImGui::FileBrowser m_saveAsFileDialog;

    BaseCustomGUI * m_newObject;
};

}

