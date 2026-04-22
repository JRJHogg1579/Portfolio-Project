#include "Application.h"

void Application::Initialise()
{
	optionManager = &OptionManager::GetInstance();

	objectManager = &ObjectManager::GetInstance();

	resourceManager = &ResourceManager::GetInstance();

	renderManager = &RenderManager::GetInstance();
	renderManager->Initialise();

	stateMachine = &StateMachine::GetInstance();
	stateMachine->Initialise(new MainMenuState());

	runtimeManager = &RuntimeManager::GetInstance();
	runtimeManager->Initialise();

	inputHandler = &InputHandler::GetInstance();
	inputHandler->Initialise();

}

void Application::Update()
{
	static auto lastTime = std::chrono::steady_clock::now();
	if (runtimeManager->IsRunning())
	{
		auto currentTime = std::chrono::steady_clock::now();
		dt = std::chrono::duration<double>(currentTime - lastTime).count();
		lastTime = currentTime;

		// Update the current state
		runtimeManager->Update(dt);
		running = runtimeManager->IsRunning();
	}
}

void Application::Render()
{
	if (runtimeManager->IsRunning())
	{
		// Render the current state
		renderManager->Render(dt);
	}

}

void Application::Cleanup()
{
	//stateMachine->Cleanup();

	// Delete handlers
	inputHandler = nullptr;
	stateMachine = nullptr;
	runtimeManager = nullptr;
	renderManager = nullptr;
	resourceManager = nullptr;
	objectManager = nullptr;
	optionManager = nullptr;
}