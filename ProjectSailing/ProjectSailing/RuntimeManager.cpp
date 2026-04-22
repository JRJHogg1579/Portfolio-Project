#include "RuntimeManager.h"

RuntimeManager& RuntimeManager::GetInstance() {
	static RuntimeManager instance;
	return instance;
}

void RuntimeManager::Initialise()
{
	objectManager = &ObjectManager::GetInstance();
	stateMachine = &StateMachine::GetInstance();
	inputHandler = &InputHandler::GetInstance();
}

void RuntimeManager::Update(float dt)
{
	inputHandler->Update();

	if (stateMachine->isRunning)
	{
		stateMachine->Update(dt);
	}

	if (running)
	{
		if (!stateMachine->optionMenu)
		{
			if (objectManager->skybox != nullptr && objectManager->skybox->IsRenderEnabled())
			{
				objectManager->skybox->Update(dt);
			}

			// Reset the tick every second
			tick += dt;
			if (tick >= 1)
			{
				tick = 0.0f + (tick - 1.0f);
			}


			// Update soa game objects
			for (int i = 0; i < objectManager->soaGameObjects.size(); i++)
			{
				// If enough time has elapsed
				if (objectManager->soaGameObjects[i]->CanUpdate(dt))
				{
					objectManager->soaGameObjects[i]->Update(i, dt);
				}
			}

			// Update aos game objects
			for (int i = 0; i < objectManager->aosGameObjects.size(); i++)
			{
				if (objectManager->aosGameObjects[i]->GetUpdateEnabled())
				{
					objectManager->aosGameObjects[i]->Update(dt);
				}
			}

			// Update UI game objects
			for (int i = 0; i < objectManager->uiObjects.size(); i++)
			{
				if (objectManager->uiObjects[i]->GetUpdateEnabled())
				{
					objectManager->uiObjects[i]->Update(dt);
				}
			}

			// Update equipment objects
			for (int i = 0; i < objectManager->equipmentObjects.size(); i++)
			{
				if (objectManager->equipmentObjects[i]->GetUpdateEnabled())
				{
					objectManager->equipmentObjects[i]->Update(dt);
				}
			}
		}
		else
		{
			for (int i = 0; i < objectManager->optionsObjects.size(); i++)
			{
				if (objectManager->optionsObjects[i]->GetUpdateEnabled())
				{
					objectManager->optionsObjects[i]->Update(dt);
				}
			}
		}
	}

}