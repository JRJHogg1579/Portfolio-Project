#include "RenderManager.h"

RenderManager& RenderManager::GetInstance() {
	static RenderManager instance;
	return instance;
}

void RenderManager::Initialise()
{
	objectManager = &ObjectManager::GetInstance();
	optionManager = &OptionManager::GetInstance();
	resourceManager = &ResourceManager::GetInstance();
	stateMachine = &StateMachine::GetInstance();

	display = new Display;
	display->CreateDisplay(optionManager->GetResolution());
	display->clearDisplay(1.0f, 1.0f, 1.0f, 1.0f);

	playerCamera = new Camera;
	playerCamera->InitCamera(glm::vec3(0, 0, -20), optionManager->GetFOV(), optionManager->GetResolution().x / optionManager->GetResolution().y, 0.01f, optionManager->GetRenderDistance());
	playerCamera->SetLook(glm::vec3(0, 0, 1));

	uiCamera = new Camera;
	uiCamera->InitCamera(glm::vec3(0, 0, 0), optionManager->GetFOV(), optionManager->GetResolution().x / optionManager->GetResolution().y, 0.5f, optionManager->GetRenderDistance());
	uiCamera->SetLook(glm::vec3(0, 0, -1));


	resourceManager->LoadShader("..\\res\\Shaders\\ScreenFboShader.vert", "..\\res\\Shaders\\ScreenFboShader.frag", SCENEFBO_SHADER);

	sceneFbo = new FrameBuffer;
	sceneFbo->GenerateFBO(optionManager->GetResolution().x, optionManager->GetResolution().y, resourceManager->GetShader(SCENEFBO_SHADER), SCENEFBO_TEXTURE);


	resourceManager->LoadShader("..\\res\\Shaders\\UiFboShader.vert", "..\\res\\Shaders\\UiFboShader.frag", UIFBO_SHADER);

	uiFbo = new FrameBuffer;
	uiFbo->GenerateFBO(optionManager->GetResolution().x, optionManager->GetResolution().y, resourceManager->GetShader(UIFBO_SHADER), UIFBO_TEXTURE);


	resourceManager->LoadShader("..\\res\\Shaders\\BackgroundFBOShader.vert", "..\\res\\Shaders\\BackgroundFBOShader.frag", BACKGROUNDFBO_SHADER);

	backgroundFbo = new FrameBuffer;
	backgroundFbo->GenerateFBO(optionManager->GetResolution().x, optionManager->GetResolution().y, resourceManager->GetShader(BACKGROUNDFBO_SHADER), UIFBO_TEXTURE);

}

void RenderManager::Render(float dt)
{
	playerCamera->Update();
	uiCamera->Update();

	timeSinceLastRender += dt;

	if (optionManager->GetFrameRateCapped())
	{
		if (timeSinceLastRender >= optionManager->GetDesFrameRate())
		{
			display->clearDisplay(0.0f, 0.0f, 0.0f, 1.0f);

			timeSinceLastRender -= optionManager->GetDesFrameRate();

			if (!stateMachine->optionMenu)
			{
				RenderObjects();
				RenderUI();
			}
			else
			{
				RenderOptions();
			}


			glEnd();
			display->swapBuffer();

		}
	}
}

void RenderManager::RenderObjects()
{
	/*if (waterFBOEnabled)
	{
		waterFbo->Bind();
		for (int i = 0; i < objectManager->aosGameObjects.size(); i++)
		{
			if (objectManager->aosGameObjects[i]->GetObjectType() == WATER)
			{
				objectManager->aosGameObjects[i]->Draw(playerCamera);
			}
		}

		waterFbo->Unbind();
	}*/


	sceneFbo->Bind();

	//if (waterFBOEnabled)
	//{
		//waterFbo->Draw(GL_TEXTURE11);
	//}

	// Render the skybox
	if (objectManager->skybox != nullptr && objectManager->skybox->IsRenderEnabled())
	{
		objectManager->skybox->Draw(playerCamera);
	}

	// Render aos objects
	for (int i = 0; i < objectManager->aosGameObjects.size(); i++)
	{
		if (objectManager->aosGameObjects[i]->GetRenderEnabled())
		{

			objectManager->aosGameObjects[i]->Draw(playerCamera);
		}
	}

	// Render soa objects
	for (int i = 0; i < objectManager->soaGameObjects.size(); i++)
	{
		if (objectManager->soaGameObjects[i]->GetRenderEnabled(i))
		{
			for (int j = 0; j < objectManager->soaGameObjects[i]->GetSize(); j++)
			{
				objectManager->soaGameObjects[i]->Render(j, playerCamera);
			}
		}
	}

	// Render equipment with ui camera
	for (int i = 0; i < objectManager->equipmentObjects.size(); i++)
	{
		if (objectManager->equipmentObjects[i]->GetRenderEnabled())
		{
			objectManager->equipmentObjects[i]->Draw(uiCamera);
		}
	}

	sceneFbo->Unbind();
}

void RenderManager::RenderUI()
{
	uiFbo->Bind();

	sceneFbo->Draw(GL_TEXTURE8);

	if (uiEnabled)
	{
		glDisable(GL_DEPTH_TEST);

		// Render UI objects
		for (int i = 0; i < objectManager->uiObjects.size(); i++)
		{
			if (objectManager->uiObjects[i]->GetRenderEnabled())
			{
				objectManager->uiObjects[i]->Draw(uiCamera);
			}
		}

		glEnable(GL_DEPTH_TEST);
	}


	uiFbo->Unbind();

	uiFbo->Draw(GL_TEXTURE9);	
	

}

void RenderManager::RenderOptions()
{
	for (int i = 0; i < objectManager->optionsObjects.size(); i++)
	{
		if (objectManager->optionsObjects[i]->GetRenderEnabled())
		{
			objectManager->optionsObjects[i]->Draw(uiCamera);
		}
	}
}