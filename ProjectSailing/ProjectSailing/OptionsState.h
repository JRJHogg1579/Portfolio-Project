#pragma once
#include "GameStateBase.h"
#include "StateMachine.h"
#include "InputHandler.h"
#include "RuntimeManager.h"
#include "TextField.h"
#include "MenuButton.h"

class OptionsState : public GameStateBase
{
public:
	void Initialise() override;
	void Update(float dt) override;
	void Cleanup() override;
	void SetMain() { mainMenu = true; }

private:

	StateMachine* stateMachine = nullptr;
	InputHandler* inputHandler = nullptr;
	RenderManager* renderManager = nullptr;
	RuntimeManager* runtimeManager = nullptr;
	ResourceManager* resourceManager = nullptr;
	ObjectManager* objectManager = nullptr;
	OptionManager* optionManager = nullptr;


	MenuButton* returnButton = nullptr;
	MenuButton* controlsButton = nullptr;
	MenuButton* controlsReturnButton = nullptr;
	MenuButton* sQuitButton = nullptr;
	MenuButton* quitButton = nullptr;

	TextField* optionsText = nullptr;

	TextField* optionsCtrlTitle = nullptr;
	TextField* optionsCtrlText1 = nullptr;
	TextField* optionsCtrlText2 = nullptr;
	TextField* optionsCtrlText3 = nullptr;
	TextField* optionsCtrlText4 = nullptr;
	TextField* optionsCtrlText5 = nullptr;

	bool mainMenu = false;
};

