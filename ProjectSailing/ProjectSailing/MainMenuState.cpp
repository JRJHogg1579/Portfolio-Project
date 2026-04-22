#include "MainMenuState.h"

void MainMenuState::Initialise()
{
	renderManager = &RenderManager::GetInstance();
	resourceManager = &ResourceManager::GetInstance();
	runtimeManager = &RuntimeManager::GetInstance();
	objectManager = &ObjectManager::GetInstance();
	inputHandler = &InputHandler::GetInstance();
	stateMachine = &StateMachine::GetInstance();


	// Load in background
	resourceManager->LoadTexture("..\\res\\Textures\\Main.png", BACKGROUND_TEXTURE);
	resourceManager->LoadShader("..\\res\\Shaders\\noBump.vert", "..\\res\\Shaders\\noBump.frag", BACKGROUNDFBO_SHADER);

	background = new Canvas(objectManager->GetID());
	background->Initialise(resourceManager->GetTexture(BACKGROUND_TEXTURE), resourceManager->GetShader(BACKGROUNDFBO_SHADER));
	objectManager->uiObjects.push_back(background);



	// Load in text resources
	resourceManager->LoadMesh("..\\res\\Models\\Square.obj", SQUARE_MESH);
	resourceManager->LoadTexture("..\\res\\Textures\\Font2.jpg", FONT_TEXTURE);
	resourceManager->LoadShader("..\\res\\Shaders\\TextShader.vert", "..\\res\\Shaders\\TextShader.frag", TEXT_SHADER);

	// TITLE
	// --------------------------------------------------------------------- //

	Transform* projectTrans = new Transform;
	projectTrans->SetPos(glm::vec3(-40.0f, 18.0f, -15.0f));
	projectTrans->SetScale(glm::vec3(4, 4, 1));
	projectTrans->SetRot(glm::vec3(0, 0, 0));

	projectText = new TextField(objectManager->GetID());
	projectText->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), projectTrans);
	projectText->SetString("project");
	objectManager->uiObjects.push_back(projectText);

	Transform* sailingTrans = new Transform(*projectTrans);
	sailingTrans->SetPos(*sailingTrans->GetPos() - glm::vec3(0,4,0));

	sailingText = new TextField(objectManager->GetID());
	sailingText->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), sailingTrans);
	sailingText->SetString("sailing");

	objectManager->uiObjects.push_back(sailingText);

	// --------------------------------------------------------------------- //

	// Buttons
	// --------------------------------------------------------------------- //

	Transform* startTrans = new Transform;
	startTrans->SetPos(glm::vec3(-40.0f, -15.0f, -15.0f));
	startTrans->SetScale(glm::vec3(2, 2, 2));

	startButton = new MenuButton(objectManager->GetID());
	startButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), startTrans);
	startButton->SetString("start game");

	objectManager->uiObjects.push_back(startButton);

	// --------------------------------------------------------------------- //

	Transform* continueTrans = new Transform(*startTrans);
	continueTrans->SetPos(*continueTrans->GetPos() - glm::vec3(0,2,0));

	continueButton = new MenuButton(objectManager->GetID());
	continueButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), continueTrans);
	continueButton->SetString("continue game");

	objectManager->uiObjects.push_back(continueButton);

	// --------------------------------------------------------------------- //

	Transform* optionsTrans = new Transform(*continueTrans);
	optionsTrans->SetPos(*optionsTrans->GetPos() - glm::vec3(0, 2, 0));

	optionsButton = new MenuButton(objectManager->GetID());
	optionsButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), optionsTrans);
	optionsButton->SetString("options");

	objectManager->uiObjects.push_back(optionsButton);

	// --------------------------------------------------------------------- //

	Transform* quitsTrans = new Transform(*optionsTrans);
	quitsTrans->SetPos(*quitsTrans->GetPos() - glm::vec3(0, 2, 0));

	quitButton = new MenuButton(objectManager->GetID());
	quitButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), quitsTrans);
	quitButton->SetString("quit");

	objectManager->uiObjects.push_back(quitButton);

	// --------------------------------------------------------------------- //

}

void MainMenuState::Update(float dt)
{
	// Button click responses
	if (startButton->GetClicked())
	{
		OptionManager::GetInstance().SetNewGame(true);
		stateMachine->nextState = new LoadingState;
	}

	if (continueButton->GetClicked())
	{
		OptionManager::GetInstance().SetNewGame(false);
		stateMachine->nextState = new LoadingState;
	}

	if (optionsButton->GetClicked())
	{
		stateMachine->previousState = stateMachine->currentState;
		OptionsState* os = new OptionsState;
		os->SetMain();
		stateMachine->nextState = os;
	}

	if (quitButton->GetClicked())
	{
		runtimeManager->Quit();
	}
}

void MainMenuState::Cleanup()
{
	objectManager->RemoveObject(projectText);
	projectText = nullptr;

	objectManager->RemoveObject(sailingText);
	sailingText = nullptr;

	objectManager->RemoveObject(startButton);
	sailingText = nullptr;

	objectManager->RemoveObject(continueButton);
	sailingText = nullptr;

	objectManager->RemoveObject(optionsButton);
	sailingText = nullptr;

	objectManager->RemoveObject(quitButton);
	sailingText = nullptr;

	stateMachine = nullptr;
	inputHandler = nullptr;
	renderManager = nullptr;
	runtimeManager = nullptr;
	resourceManager = nullptr;
	objectManager = nullptr;
}