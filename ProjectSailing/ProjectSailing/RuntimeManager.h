#pragma once
#include "ObjectManager.h"
#include "StateMachine.h"
#include "InputHandler.h"

class RuntimeManager
{
public:
	void Initialise();
	static RuntimeManager& GetInstance(); // Singleton instance 
	void Update(float dt);
	void Quit() { running = false; };
	bool IsRunning() { return running; };
	bool GetSandQ() { return sandq; };
	void SetSandQ() { sandq = true; };
private:
	RuntimeManager() = default;
	~RuntimeManager() = default;

	RuntimeManager(const RuntimeManager&) = delete;
	RuntimeManager& operator=(const RuntimeManager&) = delete;


	float tick = 0.0f;
	ObjectManager* objectManager = nullptr;
	StateMachine* stateMachine = nullptr;
	InputHandler* inputHandler = nullptr;

	bool running = true;
	bool sandq = false;
};


