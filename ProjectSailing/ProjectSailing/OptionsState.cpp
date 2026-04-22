#include "OptionsState.h"

void OptionsState::Initialise()
{
	renderManager = &RenderManager::GetInstance();
	resourceManager = &ResourceManager::GetInstance();
	runtimeManager = &RuntimeManager::GetInstance();
	objectManager = &ObjectManager::GetInstance();
	inputHandler = &InputHandler::GetInstance();
	stateMachine = &StateMachine::GetInstance();
	optionManager = &OptionManager::GetInstance();

	inputHandler->SetCursorVisibility(true);
	inputHandler->SetMouseLook(false);


	Transform* optionsTextTrans = new Transform;
	optionsTextTrans->SetPos(glm::vec3(-35, 20, -15));
	optionsTextTrans->SetScale(glm::vec3(2, 2, 1));
	optionsText = new TextField(objectManager->GetID());
	optionsText->SetObjectType(OPTIONS_TITLE);
	optionsText->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsTextTrans);
	optionsText->SetString("options");
	objectManager->optionsObjects.push_back(optionsText);

	Transform* returnButtonTrans = new Transform(*optionsTextTrans);
	returnButtonTrans->SetPos(*returnButtonTrans->GetPos() - glm::vec3(0, 4, 0));
	returnButtonTrans->SetScale(glm::vec3(2, 2, 1));
	returnButton = new MenuButton(objectManager->GetID());
	returnButton->SetObjectType(OPTIONS_RETURN);
	returnButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), returnButtonTrans);
	returnButton->SetString("return");
	returnButton->SetRenderEnabled(false);
	returnButton->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(returnButton);

	Transform* controlsButtonTrans = new Transform(*returnButtonTrans);
	controlsButtonTrans->SetPos(*controlsButtonTrans->GetPos() - glm::vec3(0, 2, 0));
	controlsButtonTrans->SetScale(glm::vec3(2, 2, 1));
	controlsButton = new MenuButton(objectManager->GetID());
	controlsButton->SetObjectType(OPTIONS_CONTROLS);
	controlsButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), controlsButtonTrans);
	controlsButton->SetString("controls");
	controlsButton->SetRenderEnabled(false);
	controlsButton->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(controlsButton);

	Transform* sQuitButtonTrans = new Transform(*controlsButtonTrans);
	sQuitButtonTrans->SetPos(*sQuitButtonTrans->GetPos() - glm::vec3(0, 2, 0));
	sQuitButtonTrans->SetScale(glm::vec3(2, 2, 1));
	sQuitButton = new MenuButton(objectManager->GetID());
	sQuitButton->SetObjectType(OPTIONS_SQUIT);
	sQuitButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), sQuitButtonTrans);
	sQuitButton->SetString("save and quit");
	sQuitButton->SetRenderEnabled(false);
	sQuitButton->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(sQuitButton);

	Transform* quitButtonTrans = new Transform(*sQuitButtonTrans);
	quitButtonTrans->SetPos(*quitButtonTrans->GetPos() - glm::vec3(0, 2, 0));
	quitButtonTrans->SetScale(glm::vec3(2, 2, 1));
	quitButton = new MenuButton(objectManager->GetID());
	quitButton->SetObjectType(OPTIONS_QUIT);
	quitButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), quitButtonTrans);
	quitButton->SetString("quit");
	quitButton->SetRenderEnabled(false);
	quitButton->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(quitButton);

	Transform* optionsCtrlTitleTrans = new Transform;
	optionsCtrlTitleTrans->SetPos(glm::vec3(-35, 20, -15));
	optionsCtrlTitleTrans->SetScale(glm::vec3(2, 2, 1));
	optionsCtrlTitle = new TextField(objectManager->GetID());
	optionsCtrlTitle->SetObjectType(OPTIONS_CTRL_TITLE);
	optionsCtrlTitle->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsCtrlTitleTrans);
	optionsCtrlTitle->SetString("controls");
	optionsCtrlTitle->SetRenderEnabled(false);
	optionsCtrlTitle->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(optionsCtrlTitle);

	Transform* controlsReturnButtonTrans = new Transform(*optionsCtrlTitleTrans);
	controlsReturnButtonTrans->SetPos(*controlsReturnButtonTrans->GetPos() - glm::vec3(0, 2, 0));
	controlsReturnButtonTrans->SetScale(glm::vec3(2, 2, 1));
	controlsReturnButton = new MenuButton(objectManager->GetID());
	controlsReturnButton->SetObjectType(OPTIONS_CTRL_RETURN);
	controlsReturnButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), controlsReturnButtonTrans);
	controlsReturnButton->SetString("return");
	controlsReturnButton->SetRenderEnabled(false);
	controlsReturnButton->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(controlsReturnButton);

	Transform* optionsCtrlText1Trans = new Transform(*controlsReturnButtonTrans);
	optionsCtrlText1Trans->SetPos(*optionsCtrlText1Trans->GetPos() - glm::vec3(0, 4, 0));
	optionsCtrlText1Trans->SetScale(glm::vec3(2, 2, 1));
	optionsCtrlText1 = new TextField(objectManager->GetID());
	optionsCtrlText1->SetObjectType(OPTIONS_CTRL1);
	optionsCtrlText1->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsCtrlText1Trans);
	optionsCtrlText1->SetString("1 - equip rod in boat");
	optionsCtrlText1->SetRenderEnabled(false);
	optionsCtrlText1->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(optionsCtrlText1);

	Transform* optionsCtrlText2Trans = new Transform(*optionsCtrlText1Trans);
	optionsCtrlText2Trans->SetPos(*optionsCtrlText2Trans->GetPos() - glm::vec3(0, 2, 0));
	optionsCtrlText2Trans->SetScale(glm::vec3(2, 2, 1));
	optionsCtrlText2 = new TextField(objectManager->GetID());
	optionsCtrlText2->SetObjectType(OPTIONS_CTRL2);
	optionsCtrlText2->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsCtrlText2Trans);
	optionsCtrlText2->SetString("left click - cast rod");
	optionsCtrlText2->SetRenderEnabled(false);
	optionsCtrlText2->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(optionsCtrlText2);

	Transform* optionsCtrlText3Trans = new Transform(*optionsCtrlText2Trans);
	optionsCtrlText3Trans->SetPos(*optionsCtrlText2Trans->GetPos() - glm::vec3(0, 2, 0));
	optionsCtrlText3Trans->SetScale(glm::vec3(2, 2, 1));
	optionsCtrlText3 = new TextField(objectManager->GetID());
	optionsCtrlText3->SetObjectType(OPTIONS_CTRL3);
	optionsCtrlText3->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsCtrlText3Trans);
	optionsCtrlText3->SetString("f - enter exit boat");
	optionsCtrlText3->SetRenderEnabled(false);
	optionsCtrlText3->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(optionsCtrlText3);

	Transform* optionsCtrlText4Trans = new Transform(*optionsCtrlText3Trans);
	optionsCtrlText4Trans->SetPos(*optionsCtrlText4Trans->GetPos() - glm::vec3(0, 2, 0));
	optionsCtrlText4Trans->SetScale(glm::vec3(2, 2, 1));
	optionsCtrlText4 = new TextField(objectManager->GetID());
	optionsCtrlText4->SetObjectType(OPTIONS_CTRL4);
	optionsCtrlText4->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsCtrlText4Trans);
	optionsCtrlText4->SetString("wasd space - foot movement");
	optionsCtrlText4->SetRenderEnabled(false);
	optionsCtrlText4->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(optionsCtrlText4);

	Transform* optionsCtrlText5Trans = new Transform(*optionsCtrlText4Trans);
	optionsCtrlText5Trans->SetPos(*optionsCtrlText5Trans->GetPos() - glm::vec3(0, 2, 0));
	optionsCtrlText5Trans->SetScale(glm::vec3(2, 2, 1));
	optionsCtrlText5 = new TextField(objectManager->GetID());
	optionsCtrlText5->SetObjectType(OPTIONS_CTRL5);
	optionsCtrlText5->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsCtrlText5Trans);
	optionsCtrlText5->SetString("q e - boat sail - a d - turn boat");
	optionsCtrlText5->SetRenderEnabled(false);
	optionsCtrlText5->SetUpdateEnabled(false);
	objectManager->optionsObjects.push_back(optionsCtrlText5);



	optionsText = (TextField*)objectManager->FindObjectOfType(OPTIONS_TITLE);
	optionsText->SetRenderEnabled(true);
	optionsText->SetUpdateEnabled(true);

	//returnButton = (MenuButton*)objectManager->FindObjectOfType(OPTIONS_RETURN);
	returnButton->SetRenderEnabled(true);
	returnButton->SetUpdateEnabled(true);
	//controlsButton = (MenuButton*)objectManager->FindObjectOfType(OPTIONS_CONTROLS);
	controlsButton->SetRenderEnabled(true);
	controlsButton->SetUpdateEnabled(true);
	//sQuitButton = (MenuButton*)objectManager->FindObjectOfType(OPTIONS_SQUIT);
	if (!mainMenu)
	{
		sQuitButton->SetRenderEnabled(true);
		sQuitButton->SetUpdateEnabled(true);
	}

	//quitButton = (MenuButton*)objectManager->FindObjectOfType(OPTIONS_QUIT);
	quitButton->SetRenderEnabled(true);
	quitButton->SetUpdateEnabled(true);


	/*optionsCtrlTitle = (TextField*)objectManager->FindObjectOfType(OPTIONS_CTRL_TITLE);
	optionsCtrlText1 = (TextField*)objectManager->FindObjectOfType(OPTIONS_CTRL1);
	optionsCtrlText2 = (TextField*)objectManager->FindObjectOfType(OPTIONS_CTRL2);
	optionsCtrlText3 = (TextField*)objectManager->FindObjectOfType(OPTIONS_CTRL3);
	optionsCtrlText4 = (TextField*)objectManager->FindObjectOfType(OPTIONS_CTRL4);
	optionsCtrlText5 = (TextField*)objectManager->FindObjectOfType(OPTIONS_CTRL5);*/


	controlsReturnButton = (MenuButton*)objectManager->FindObjectOfType(OPTIONS_CTRL_RETURN);

}

void OptionsState::Update(float dt)
{
	if (returnButton->GetClicked())
	{
		stateMachine->nextState = stateMachine->previousState;
		stateMachine->previousState = nullptr;

		if (!mainMenu)
		{
			inputHandler->SetCursorVisibility(false);
			inputHandler->SetMouseLook(true);
		}
	}

	if (controlsButton->GetClicked())
	{
		optionsCtrlTitle->SetRenderEnabled(true);
		optionsCtrlTitle->SetUpdateEnabled(true);
		optionsCtrlText1->SetRenderEnabled(true);
		optionsCtrlText1->SetUpdateEnabled(true);
		optionsCtrlText2->SetRenderEnabled(true);
		optionsCtrlText2->SetUpdateEnabled(true);
		optionsCtrlText3->SetRenderEnabled(true);
		optionsCtrlText3->SetUpdateEnabled(true);
		optionsCtrlText4->SetRenderEnabled(true);
		optionsCtrlText4->SetUpdateEnabled(true);
		optionsCtrlText5->SetRenderEnabled(true);
		optionsCtrlText5->SetUpdateEnabled(true);
		controlsReturnButton->SetRenderEnabled(true);
		controlsReturnButton->SetUpdateEnabled(true);

		optionsText->SetRenderEnabled(false);
		optionsText->SetUpdateEnabled(false);
		returnButton->SetRenderEnabled(false);
		returnButton->SetUpdateEnabled(false);
		controlsButton->SetRenderEnabled(false);
		controlsButton->SetUpdateEnabled(false);
		sQuitButton->SetRenderEnabled(false);
		sQuitButton->SetUpdateEnabled(false);
		quitButton->SetRenderEnabled(false);
		quitButton->SetUpdateEnabled(false);

		controlsButton->SetClicked(false);
	}

	if (controlsReturnButton->GetClicked())
	{
		optionsCtrlTitle->SetRenderEnabled(false);
		optionsCtrlTitle->SetUpdateEnabled(false);
		optionsCtrlText1->SetRenderEnabled(false);
		optionsCtrlText1->SetUpdateEnabled(false);
		optionsCtrlText2->SetRenderEnabled(false);
		optionsCtrlText2->SetUpdateEnabled(false);
		optionsCtrlText3->SetRenderEnabled(false);
		optionsCtrlText3->SetUpdateEnabled(false);
		optionsCtrlText4->SetRenderEnabled(false);
		optionsCtrlText4->SetUpdateEnabled(false);
		optionsCtrlText5->SetRenderEnabled(false);
		optionsCtrlText5->SetUpdateEnabled(false);
		controlsReturnButton->SetRenderEnabled(false);
		controlsReturnButton->SetUpdateEnabled(false);

		optionsText->SetRenderEnabled(true);
		optionsText->SetUpdateEnabled(true);
		returnButton->SetRenderEnabled(true);
		returnButton->SetUpdateEnabled(true);
		controlsButton->SetRenderEnabled(true);
		controlsButton->SetUpdateEnabled(true);

		if (!mainMenu)
		{
			sQuitButton->SetRenderEnabled(true);
			sQuitButton->SetUpdateEnabled(true);
		}

		quitButton->SetRenderEnabled(true);
		quitButton->SetUpdateEnabled(true);

		controlsReturnButton->SetClicked(false);
	}

	if (sQuitButton->GetClicked())
	{
		runtimeManager->SetSandQ();
		stateMachine->nextState = stateMachine->previousState;
		stateMachine->previousState = nullptr;
	}

	if (quitButton->GetClicked())
	{
		runtimeManager->Quit();
	}

}

void OptionsState::Cleanup()
{

	objectManager->RemoveObject(returnButton);
	returnButton = nullptr;

	objectManager->RemoveObject(controlsButton);
	controlsButton = nullptr;

	objectManager->RemoveObject(controlsReturnButton);
	controlsReturnButton = nullptr;

	objectManager->RemoveObject(sQuitButton);
	sQuitButton = nullptr;

	objectManager->RemoveObject(quitButton);
	quitButton = nullptr;

	objectManager->RemoveObject(optionsText);
	optionsText = nullptr;

	objectManager->RemoveObject(optionsCtrlTitle);
	optionsCtrlTitle = nullptr;

	objectManager->RemoveObject(optionsCtrlText1);
	optionsCtrlText1 = nullptr;

	objectManager->RemoveObject(optionsCtrlText2);
	optionsCtrlText2 = nullptr;

	objectManager->RemoveObject(optionsCtrlText3);
	optionsCtrlText3 = nullptr;

	objectManager->RemoveObject(optionsCtrlText4);
	optionsCtrlText4 = nullptr;

	objectManager->RemoveObject(optionsCtrlText5);
	optionsCtrlText5 = nullptr;

	stateMachine = nullptr;
	inputHandler = nullptr;
	renderManager = nullptr;
	runtimeManager = nullptr;
	resourceManager = nullptr;
	objectManager = nullptr;
	optionManager = nullptr;
}