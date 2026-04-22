#pragma once
//#define STBI_MSC_SECURE_CRT
#include "Display.h"
#include "InputHandler.h"
#include <chrono>
#include "StateMachine.h"
#include "MainMenuState.h"

class Application
{
public:
	void Initialise();
	void Update();
	void Render();
	void Cleanup();

	bool running = true;
	float dt = 0.0f;

	//Display* display = nullptr;
	InputHandler* inputHandler = nullptr;
	StateMachine* stateMachine = nullptr;
	RuntimeManager* runtimeManager = nullptr;
	RenderManager* renderManager = nullptr;
	ResourceManager* resourceManager = nullptr;
	ObjectManager* objectManager = nullptr;
	OptionManager* optionManager = nullptr;
};
