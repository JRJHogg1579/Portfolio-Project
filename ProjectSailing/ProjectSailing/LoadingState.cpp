#include "LoadingState.h"



void LoadingState::Initialise()
{
	renderManager = &RenderManager::GetInstance();
	resourceManager = &ResourceManager::GetInstance();
	runtimeManager = &RuntimeManager::GetInstance();
	objectManager = &ObjectManager::GetInstance();
	inputHandler = &InputHandler::GetInstance();
	stateMachine = &StateMachine::GetInstance();


	// Change the background
	background = (Canvas*)objectManager->FindObjectOfType(BACKGROUND);

	resourceManager->LoadTexture("..\\res\\Textures\\Loading.png", LOADING_TEXTURE);

	background->ChangeTexture(resourceManager->GetTexture(LOADING_TEXTURE));

	// Add a text bar for loading
	Transform* projectTrans = new Transform;
	projectTrans->SetPos(glm::vec3(-40.0f, -20.0f, -15.0f));
	projectTrans->SetScale(glm::vec3(4, 4, 1));
	projectTrans->SetRot(glm::vec3(0, 0, 0));

	loadingText = new TextField(objectManager->GetID());
	loadingText->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), projectTrans);
	loadingText->SetString("loading models");
	objectManager->uiObjects.push_back(loadingText);

	// Add a button to continue
	Transform* buttonTransform = new Transform;
	buttonTransform->SetPos(glm::vec3(-4.0f, -1.0f, -15.0f));
	buttonTransform->SetScale(glm::vec3(2, 2, 1));

	continueButton = new MenuButton(objectManager->GetID());
	continueButton->Initialise(resourceManager->GetMesh(SQUARE_MESH), resourceManager->GetShader(TEXT_SHADER), resourceManager->GetTexture(FONT_TEXTURE), buttonTransform);
	continueButton->SetString("play");
	continueButton->SetRenderEnabled(false);
	continueButton->SetUpdateEnabled(false);
	objectManager->uiObjects.push_back(continueButton);



	// Push back all the resources to be loaded
	meshList.push_back(new MeshLoad("..\\res\\Models\\FishingRod2.obj", FISHING_ROD_MESH));
	meshList.push_back(new MeshLoad("..\\res\\Models\\Water.obj", WATER_MESH));
	meshList.push_back(new MeshLoad("..\\res\\Models\\Ball.obj", BALL_MESH));
	meshList.push_back(new MeshLoad("..\\res\\Models\\Mast.obj", MAST_MESH));
	meshList.push_back(new MeshLoad("..\\res\\Models\\Boat.obj", BOAT_MESH));
	meshList.push_back(new MeshLoad("..\\res\\Models\\Fish.obj", FISH_MESH));

	meshList.push_back(new MeshLoad("..\\res\\Models\\SquareCentred.obj", CENTRE_SQUARE_MESH));
	meshList.push_back(new MeshLoad("..\\res\\Islands\\Island1\\terrain.obj", ISLAND_MESH1));

	texList.push_back(new TextureLoad("..\\res\\Textures\\wood.jpg", WOOD_TEXTURE));
	texList.push_back(new TextureLoad("..\\res\\Textures\\FabricTexture.jpg", CLOTH_TEXTURE));

	texList.push_back(new TextureLoad("..\\res\\Textures\\WindArrow.png", ARROW_TEXTURE));
	texList.push_back(new TextureLoad("..\\res\\Textures\\rock.jpg", ROCK_TEXTURE));
	texList.push_back(new TextureLoad("..\\res\\Textures\\sand.jpg", SAND_TEXTURE));
	texList.push_back(new TextureLoad("..\\res\\Textures\\grass.jpg", GRASS_TEXTURE));
	texList.push_back(new TextureLoad("..\\res\\Textures\\String.jpg", STRING_TEXTURE));

	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\SkyboxShader.vert", "..\\res\\Shaders\\SkyboxShader.frag", SKYBOX_SHADER));
	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\noBump.vert", "..\\res\\Shaders\\noBump.frag", BASE_SHADER));
	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\WaterShader.vert", "..\\res\\Shaders\\WaterShader.frag", WATER_SHADER));
	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\BoatShader.vert", "..\\res\\Shaders\\BoatShader.frag", BOAT_SHADER));
	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\TerrainShader.vert", "..\\res\\Shaders\\TerrainShader.frag", TERRAIN_SHADER));
	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\FishingRodShader.vert", "..\\res\\Shaders\\FishingRodShader.frag", FISHING_ROD_SHADER));
	shaderList.push_back(new ShaderLoad("..\\res\\Shaders\\FishShader.vert", "..\\res\\Shaders\\FishShader.frag", FISH_SHADER));
}

void LoadingState::Update(float dt)
{
	// Load Meshes
	if (loadingState == 0)
	{
		resourceManager->LoadMesh(meshList[loadNum]->filename, meshList[loadNum]->tag);

		loadNum++;
		if (loadNum == meshList.size())
		{
			loadingState++;
			loadNum = 0;
			loadingText->ChangeString("loading textures");
		}
	}
	//Load Textures
	else if (loadingState == 1)
	{
		resourceManager->LoadTexture(texList[loadNum]->filename, texList[loadNum]->tag);

		loadNum++;
		if (loadNum == texList.size())
		{
			loadingState++;
			loadNum = 0;
			loadingText->ChangeString("loading shaders");
		}
	}
	// Load Shaders
	else if (loadingState == 2)
	{
		if (shaderList[loadNum]->geo)
		{
			resourceManager->LoadShader(shaderList[loadNum]->vert, shaderList[loadNum]->geom, shaderList[loadNum]->frag, shaderList[loadNum]->tag);
		}
		else
		{
			resourceManager->LoadShader(shaderList[loadNum]->vert, shaderList[loadNum]->frag, shaderList[loadNum]->tag);
		}

		loadNum++;

		if (loadNum == shaderList.size())
		{
			loadingState++;
			loadNum = 0;
			loadingText->ChangeString("loading skybox");

		}
	}
	else if (loadingState == 3)
	{

		objectManager->skybox = new Skybox;
		objectManager->skybox->Initialise(resourceManager->GetShader(SKYBOX_SHADER));


		loadingText->ChangeString("loading options");

		loadingState++;

	}	else if (loadingState == 4)
	{

		// Load in objects for the object menu



		loadingText->ChangeString("loading complete");

		loadingState++;

		// Enable the continue button once loading is finished
		continueButton->SetRenderEnabled(true);
		continueButton->SetUpdateEnabled(true);
	}
	else
	{
		if (continueButton->GetClicked())
		{
			stateMachine->nextState = new SailingState;
		}
	}


}

void LoadingState::Cleanup()
{

	objectManager->RemoveObject(background);
	background = nullptr;

	objectManager->RemoveObject(continueButton);
	continueButton = nullptr;

	objectManager->RemoveObject(loadingText);
	loadingText = nullptr;

	stateMachine = nullptr;
	inputHandler = nullptr;
	renderManager = nullptr;
	runtimeManager = nullptr;
	resourceManager = nullptr;
	objectManager = nullptr;
}