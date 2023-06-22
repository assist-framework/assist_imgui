#include <assist/core/visual/FlowView.h>
#include <assist/core/visual/custom_gui/MainGUI/LeftPane.h>
#include <assist/core/visual/custom_gui/MainGUI/RightPane.h>
#include <assist/core/visual/custom_gui/MainGUI/MainView.h>
#include <assist/core/visual/custom_gui/MainGUI/PopUpContainer.h>
#include <assist/core/visual/MenuBar.h>
#include <assist/core/visual/custom_gui/CustomGuiContext.h>
#include <assist/core/visual/custom_gui/BaseCustomGUI.h>
#include <assist/core/helper/NameDecoder.h>
#include <assist/core/model/ContextNode.h>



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
	getContext()->internalData().get_or_create<RightPane>();
	getContext()->internalData().get_or_create<PopUp>();

	m_guiItem.push_back(getContext()->internalData().get<LeftPane>());
	m_guiItem.push_back(getContext()->internalData().get<MainView>()); //The order matters !
	m_guiItem.push_back(getContext()->internalData().get<RightPane>()); //The order matters !
	m_guiItem.push_back(getContext()->internalData().get<PopUp>()); //The order matters !

	m_guiItem[0]->init();
	m_guiItem[1]->init();
	m_guiItem[2]->init();
	m_guiItem[3]->init();
}

void FlowView::reinitVisu()
{
	getContext()->internalData().clear<LeftPane>();
	getContext()->internalData().clear<MainView>();
	getContext()->internalData().clear<RightPane>();
	getContext()->internalData().clear<PopUp>();


	//INFO : no need to delete them because it is registered as shared pointers in the internalDataContainer,
	// so clearing it will destroy it

	m_guiItem[0] = getContext()->internalData().get_or_create<LeftPane>();
	m_guiItem[1] = getContext()->internalData().get_or_create<MainView>();
	m_guiItem[2] = getContext()->internalData().get_or_create<RightPane>();
	m_guiItem[3] = getContext()->internalData().get_or_create<PopUp>();

	m_guiItem[0]->init();
	m_guiItem[1]->init();
	m_guiItem[2]->init();
	m_guiItem[3]->init();


}

void FlowView::testKeys()
{
	//Save
	if(testCtrl_plus_Key(ImGuiKey_S))
	{
        save(assist::core::helper::FileRepository::getScenePath());
	}

	//Ctrl+D
	if(testCtrl_plus_Key(ImGuiKey_D))
	{
        std::unordered_map<core::TaskNode*,core::TaskNode*> taskParentChildMap;
		std::unordered_map<core::BaseDataNode*,core::BaseDataNode*> dataParentChildMap;


        //Node creation
		for(auto node: m_selectedNodes)
		{
            if(!node.second) continue;
            
			core::BaseNode* copiedNode = node.first->duplicateToContext();


            core::TaskNode *copiedTaskNode;
            core::BaseDataNode *copiedDataNode;
            if ((copiedTaskNode = dynamic_cast<core::TaskNode *>(copiedNode))) {
                taskParentChildMap[dynamic_cast<core::TaskNode *>(node.first)] = copiedTaskNode;
            } else if ((copiedDataNode = dynamic_cast<core::BaseDataNode *>(copiedNode))) {
                dataParentChildMap[dynamic_cast<core::BaseDataNode *>(node.first)] = copiedDataNode;
            }
		}

		//link creation
        for(std::pair<const core::TaskNode*,core::TaskNode*> currPC : taskParentChildMap)
		{
			for(auto & link : currPC.first->getInputLinks())
			{
				core::BaseDataNode* linkedData = dynamic_cast<core::BaseDataNode*>(link->getLinked());
				if(linkedData && (dataParentChildMap.find(linkedData) != dataParentChildMap.end()))
					core::utils::getObjectFromName(link->getName(),currPC.second->getInputLinks())->connect(dataParentChildMap[linkedData]);

				core::BaseDataLinkInOut* linkedInout = dynamic_cast<core::BaseDataLinkInOut*>(link->getLinked());
                if(! linkedInout) continue;
                core::TaskNode* tn = dynamic_cast<core::TaskNode*>(linkedInout->getOwner());
                if (! tn) continue;

                if (taskParentChildMap.find(tn) != taskParentChildMap.end())
                    core::utils::getObjectFromName(link->getName(),currPC.second->getInputLinks())->connect(core::utils::getObjectFromName(linkedInout->getName(),taskParentChildMap[tn]->getInOutputLinks()));

			}
			for(auto & link : currPC.first->getOutputLinks())
			{
				core::BaseDataNode* linkedData = dynamic_cast<core::BaseDataNode*>(link->getLinked());
				if(linkedData && (dataParentChildMap.find(linkedData) != dataParentChildMap.end()))
					core::utils::getObjectFromName(link->getName(),currPC.second->getOutputLinks())->connect(dataParentChildMap[linkedData]);
			}

			for(auto & link : currPC.first->getInOutputLinks())
			{
				core::BaseDataNode* linkedData = dynamic_cast<core::BaseDataNode*>(link->getLinked());
				if(linkedData && (dataParentChildMap.find(linkedData) != dataParentChildMap.end()))
				{
					core::utils::getObjectFromName(link->getName(),currPC.second->getInOutputLinks())->connect(dataParentChildMap[linkedData]);
					continue;
				}

				core::BaseDataLinkInOut* linkedInout = dynamic_cast<core::BaseDataLinkInOut*>(link->getLinked());
                if(! linkedInout) continue;
                core::TaskNode* tn = dynamic_cast<core::TaskNode*>(link->getOwner());
                if (! tn) continue;

                if(taskParentChildMap.find(tn) != taskParentChildMap.end()) {
                    core::utils::getObjectFromName(link->getName(),currPC.second->getInOutputLinks())->connect(core::utils::getObjectFromName(linkedInout->getName(),taskParentChildMap[tn]->getInOutputLinks()));
                }
			}

//            for(auto & link : currPC.first->getSignal())
//			{
//                const std::set<core::BaseDataContainer*> linkedData = link->getLinked();
//				for(auto linkedSignal : linkedData)
//				{
//                    std::cerr << "I DON'T KNOW HOW TO DUPLICATE SIGNALS .... PAUL ??? " << std::endl;
//					auto destOwner = taskParentChildMap.find(dynamic_cast<core::TaskNode*>(linkedSignal->getOwner()));
//					if( destOwner != taskParentChildMap.end())
//						core::utils::getObjectFromName(link->getName(),currPC.second->getSignaIn())->connect(core::utils::getObjectFromName(linkedSignal->getName(),destOwner->second->getSignalOut()));

//				}

//			}
		}
        for( auto GUI : CustomGuiContext::getGUIContext()->getGuiItems())
            GUI->nodesDuplicated(this,taskParentChildMap,dataParentChildMap);


        core::helper::Scheduler::executeLater([this,taskParentChildMap,dataParentChildMap]() //Let Node editor draw them once before selecting them
        {
            //Select newly created nodes
            for(auto node : taskParentChildMap)
            {
                m_selectedNodes[dynamic_cast<core::BaseNode*>(node.first)] = false;
                m_selectedNodes[dynamic_cast<core::BaseNode*>(node.second)] = true;
            }
            for(auto node : dataParentChildMap)
            {
                m_selectedNodes[dynamic_cast<core::BaseNode*>(node.first)] = false;
                m_selectedNodes[dynamic_cast<core::BaseNode*>(node.second)] = true;
            }
        });
	}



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

	std::vector<std::shared_ptr<TemporaryPopUp>> drawnPopUps;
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


	showCTXPopup(getContext());

    //This section goal is to avoid memory leak when deleting a node. This is only executed when a node is added or deleted 
    if(m_selectedNodes.size() != (core::Context::getRootContext()->getDatas().size() + core::Context::getRootContext()->getTasks().size()))
    {
        std::map<core::BaseNode *, bool> m_nodes;
//        m_nodes.reserve((core::Context::getRootContext()->getData().size() + core::Context::getRootContext()->getTasks().size()));
        for(auto data : core::Context::getRootContext()->getDatas())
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

void FlowView::showCTXPopup(core::Context* ctx)
{
	for(auto& task : ctx->getTasks())
	{
		task->internalData().get_or_create<TemporaryPopUpContainer>()->doCycle();
	}
	for(auto& data : ctx->getDatas())
	{
		data->internalData().get_or_create<TemporaryPopUpContainer>()->doCycle();
	}
	for(auto& context : ctx->getContexts())
	{
		context->internalData().get_or_create<TemporaryPopUpContainer>()->doCycle();
		showCTXPopup(context);
	}
}

void FlowView::save(const std::string & filename) {
	core::helper::XmlLoader::saveXML(filename , getContext());
	core::helper::XmlLoader::saveView(filename + ".view", getContext());

}

void FlowView::load(const std::string & filename) {
	std::cout << "Loading file " << filename<<" ..."<<std::endl;
    if(core::helper::XmlLoader::loadXML(filename,getContext()))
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
