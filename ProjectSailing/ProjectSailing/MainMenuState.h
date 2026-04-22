#pragma once
#include "LoadingState.h"

class MainMenuState : public GameStateBase
{
public:
	void Initialise() override;
	void Update(float dt) override;
	void Cleanup() override;

private:
	StateMachine* stateMachine = nullptr;
	InputHandler* inputHandler = nullptr;
	RenderManager* renderManager = nullptr;
	RuntimeManager* runtimeManager = nullptr;
	ResourceManager* resourceManager = nullptr;
	ObjectManager* objectManager = nullptr;

	TextField* projectText = nullptr;
	TextField* sailingText = nullptr;

	MenuButton* startButton = nullptr;
	MenuButton* continueButton = nullptr;
	MenuButton* optionsButton = nullptr;
	MenuButton* quitButton = nullptr;

	Canvas* background = nullptr;

};

