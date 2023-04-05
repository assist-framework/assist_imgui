#include <assist/core/visual/FlowView.h>
//#include <assist/core/visual/custom_gui/NodeView.h>
#include <assist/core/visual/custom_gui/MainGUI/LeftPane.h>
//#include <assist/core/visual/custom_gui/MainGUI/RightPane.h>
#include <assist/core/visual/custom_gui/MainGUI/MainView.h>
#include <assist/core/visual/custom_gui/CustomGUI/ContextInspector.h>
#include <assist/core/visual/MenuBar.h>
//#include <assist/core/visual/drawing/DataNodeGui.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/helper/NameDecoder.h>



namespace assist::visual {




FlowView::FlowView(core::Context * fc)
: m_context(fc)
{

	m_menubar = new MenuBar();
	initVisu();
}

FlowView::~FlowView() {

}

void FlowView::initVisu()
{
	getContext()->internalData().get_or_create<LeftPane>();
	getContext()->internalData().get_or_create<MainView>();
//	getContext()->internalData().get_or_create<RightPane>();

	m_guiItem.push_back(getContext()->internalData().get<LeftPane>());
	m_guiItem.push_back(getContext()->internalData().get<MainView>()); //The order matters !
//	m_guiItem.push_back(getContext()->internalData().get<RightPane>()); //The order matters !

	m_guiItem[0]->init();
	m_guiItem[1]->init();
//	m_guiItem[2]->init();
}

void FlowView::reinitVisu()
{
//	delete m_guiItem[0];
//	delete m_guiItem[1];

	getContext()->internalData().clear<LeftPane>();
	getContext()->internalData().clear<MainView>();
//	getContext()->internalData().clear<RightPane>();


	//INFO : no need to delete them because it is registered as shared pointers in the internalDataContainer,
	// so clearing it will destroy it

	m_guiItem[0] = getContext()->internalData().get_or_create<LeftPane>();
	m_guiItem[1] = getContext()->internalData().get_or_create<MainView>();
//	m_guiItem[2] = getContext()->internalData().get_or_create<RightPane>();

	m_guiItem[0]->init();
	m_guiItem[1]->init();
//	m_guiItem[2]->init();


}

void FlowView::testKeys()
{
	//Save
	if(testCtrl_plus_Key(ImGuiKey_S))
	{
//		if (core::helper::XmlLoader::saveXML(assist::core::helper::FileRepository::getScenePath(),getContext())) {
			save(assist::core::helper::FileRepository::getScenePath());
//		}
	}

	//Ctrl+D
//	if(testCtrl_plus_Key(ImGuiKey_D))
//	{

//		m_copiedNodes = selectedNodes();
//		ImVec2 topLeft(std::numeric_limits<float>::max(),std::numeric_limits<float>::max());
//		ImVec2 bottomRight(-std::numeric_limits<float>::max(),-std::numeric_limits<float>::max());
//		for(ed::NodeId & edId : m_copiedNodes)
//		{
//			BaseNodeGui* nodeGui = edId.AsPointer<BaseNodeGui>()->getNode()->internalData().get<BaseNodeGui>();
//			ImVec2 NodePose = ImVec2(nodeGui->getPosition().x(),nodeGui->getPosition().y());
//			ImVec2 NodeSize = ed::GetNodeSize(nodeGui->getId());
//			if(nodeGui)
//			{
//				if(NodePose.x<topLeft.x)
//					topLeft.x = NodePose.x;
//				if(NodePose.y<topLeft.y)
//					topLeft.y = NodePose.y;
//
//				if((NodePose+NodeSize).x>bottomRight.x)
//					bottomRight.x = (NodePose+NodeSize).x;
//				if((NodePose+NodeSize).y>bottomRight.y)
//					bottomRight.y = (NodePose+NodeSize).y;
//			}
//
//		}
//
//
//		ImVec2 copiedTopLeft = ImVec2(bottomRight.x,topLeft.y /*+ 0.2*(bottomRight.y-topLeft.y)*/);
//		std::vector<ed::NodeId> copiedID;
//		copiedID.reserve(m_copiedNodes.size());
//
//		std::unordered_map<const core::TaskNode*,core::TaskNode*> taskParentChildMap;
//		std::unordered_map<const core::BaseDataNode*,core::BaseDataNode*> dataParentChildMap;
//
//		//Node creation
//		for(ed::NodeId & edId : m_copiedNodes)
//		{
//			core::BaseNode* copiedNode = edId.AsPointer<BaseNodeGui>()->getNode()->duplicateToContext();
//
//			BaseNodeGui* origNodeGui = edId.AsPointer<BaseNodeGui>()->getNode()->internalData().get<BaseNodeGui>();
//			if(origNodeGui)
//			{
//				core::TaskNode *copiedTaskNode;
//				core::BaseDataNode *copiedDataNode;
//                if ((copiedTaskNode = dynamic_cast<core::TaskNode *>(copiedNode))) {
//					taskParentChildMap[dynamic_cast<core::TaskNode *>(origNodeGui->getNode())] = copiedTaskNode;
//					copiedTaskNode->internalData().set<BaseNodeGui>(new NodeTaskGui(copiedTaskNode));
//                } else if ((copiedDataNode = dynamic_cast<core::BaseDataNode *>(copiedNode))) {
//					dataParentChildMap[dynamic_cast<core::BaseDataNode *>(origNodeGui->getNode())] = copiedDataNode;
//					copiedDataNode->internalData().set<BaseNodeGui>(new DataNodeGui(copiedDataNode));
//				}
//
//				copiedNode->internalData().get<BaseNodeGui>()->setPosition(ImVec2(origNodeGui->getPosition().x(),origNodeGui->getPosition().y())-topLeft + copiedTopLeft);
//
//				copiedID.push_back(copiedNode->internalData().get<BaseNodeGui>()->getId());
//
//			}
//		}
//
//		//link creation
//		for(std::pair<const core::TaskNode*,core::TaskNode*> currPC : taskParentChildMap)
//		{
//			for(auto & link : currPC.first->getInputLinks())
//			{
//				core::BaseDataNode* linkedData = dynamic_cast<core::BaseDataNode*>(link->getLinked());
//				if(linkedData && (dataParentChildMap.find(linkedData) != dataParentChildMap.end()))
//					core::utils::getObjectFromName(link->getName(),currPC.second->getInputLinks())->connect(dataParentChildMap[linkedData]);
//
//				core::BaseDataLinkInOut* linkedInout = dynamic_cast<core::BaseDataLinkInOut*>(link->getLinked());
//				if(linkedInout && (taskParentChildMap.find(linkedInout->getOwner()) != taskParentChildMap.end()))
//				{
//					core::utils::getObjectFromName(link->getName(),currPC.second->getInputLinks())->connect(core::utils::getObjectFromName(linkedInout->getName(),taskParentChildMap[linkedInout->getOwner()]->getInOutputLinks()));
//				}
//
//			}
//			for(auto & link : currPC.first->getOutputLinks())
//			{
//				core::BaseDataNode* linkedData = dynamic_cast<core::BaseDataNode*>(link->getLinked());
//				if(linkedData && (dataParentChildMap.find(linkedData) != dataParentChildMap.end()))
//					core::utils::getObjectFromName(link->getName(),currPC.second->getOutputLinks())->connect(dataParentChildMap[linkedData]);
//			}
//			for(auto & link : currPC.first->getInOutputLinks())
//			{
//				core::BaseDataNode* linkedData = dynamic_cast<core::BaseDataNode*>(link->getLinked());
//				if(linkedData && (dataParentChildMap.find(linkedData) != dataParentChildMap.end()))
//				{
//					core::utils::getObjectFromName(link->getName(),currPC.second->getInOutputLinks())->connect(dataParentChildMap[linkedData]);
//					continue;
//				}
//
//				core::BaseDataLinkInOut* linkedInout = dynamic_cast<core::BaseDataLinkInOut*>(link->getLinked());
//				if(linkedInout && (taskParentChildMap.find(linkedInout->getOwner()) != taskParentChildMap.end()))
//				{
//					core::utils::getObjectFromName(link->getName(),currPC.second->getInOutputLinks())->connect(core::utils::getObjectFromName(linkedInout->getName(),taskParentChildMap[linkedInout->getOwner()]->getInOutputLinks()));
//				}
//			}
//		}
//
//		core::helper::Scheduler::executeAsync( //To let Node-Editor draw it to instanciate it
//				[copiedID]()
//				{
//					ed::ClearSelection();
//					for ( auto id : copiedID)
//						ed::SelectNode(id, true); //Better UI gestion
//				}
//		);
////			 m_selectedNodes = copiedID;
//		m_copiedNodes = copiedID; // To always shift new copy if multiple past is done
//	}
}

void FlowView::imgui_frame(ImGuiMainWindow *)
{
	core::helper::AdvancedTimer::stepBegin("Frame draw");

    testKeys();

	m_menubar->draw(this);
	bool smthHasBeenDrawn = false;
	for (auto item : m_guiItem)
		smthHasBeenDrawn |= item->draw(this);

	if(!smthHasBeenDrawn)
	{
		auto availableContentSize = ImGui::GetContentRegionAvail();

		auto padSize = ImGui::CalcTextSize("Nothing to draw, create an item in the `GUI Tabs` menu.");
		ImGui::SetCursorPos(availableContentSize/2 - padSize/2);
		ImGui::Text("Nothing to draw, create an item in the `GUI Tabs` menu.");

	}

	std::vector<std::shared_ptr<PopUp>> drawnPopUps;
	drawnPopUps.reserve(m_popups.size());
	for(auto popupItem : m_popups)
	{
		if(!popupItem->closed())
		{
			drawnPopUps.push_back(popupItem);
			popupItem->draw();
		}
	}
	m_popups = drawnPopUps;

    if(m_selectedNodes.size() != (core::Context::getRootContext()->getData().size() + core::Context::getRootContext()->getTasks().size()))
    {
        std::cout<<"Selected node update"<<std::endl;
        std::map<core::BaseNode *, bool> m_nodes;
//        m_nodes.reserve((core::Context::getRootContext()->getData().size() + core::Context::getRootContext()->getTasks().size()));
        for(auto data : core::Context::getRootContext()->getData())
        {
            std::map<core::BaseNode *, bool>::iterator it = m_selectedNodes.find(data) ;
            if(it != m_selectedNodes.end())
                m_nodes[data] = it->second;
            else
                m_nodes[data]= false;
        }
        for(auto task : core::Context::getRootContext()->getTasks())
        {
            std::map<core::BaseNode *, bool>::iterator it = m_selectedNodes.find(task) ;
            if(it != m_selectedNodes.end())
                m_nodes[task] = it->second;
            else
                m_nodes[task]= false;
        }
        m_selectedNodes = m_nodes;

    }

	core::helper::AdvancedTimer::stepEnd("Frame draw");

}

void FlowView::save(const std::string & filename) {
	core::helper::XmlLoader::saveXML(filename , getContext());
	core::helper::XmlLoader::saveView(filename + ".view", getContext());

}

void FlowView::load(const std::string & filename) {
	std::cout << "Loading file " << filename<<" ..."<<std::endl;
	if(core::helper::XmlLoader::loadXML(filename,getContext()));
	{
		std::cout << " -> File : " << filename<<" loaded !"<<std::endl;
		if (std::filesystem::exists(filename + std::string(".view")))
		{
			std::cout << " -> Trying view file ...";

			if(core::helper::XmlLoader::loadView(filename + std::string(".view"),
												 getContext()))
			{
				std::cout << " -> View file loaded !" << std::endl;
				reinitVisu();
			}
		}
	}
}


}
