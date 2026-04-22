#pragma once
#include "GameStateBase.h"


class StateMachine
{
public:	
	static StateMachine& GetInstance(); // Singleton instance 

	void Initialise(GameStateBase* initalState);
	void Update(float dt);
	void Cleanup();


	// Three pointers to the current, previous and next gamestates
	GameStateBase* currentState = nullptr;
	GameStateBase* nextState = nullptr;
	GameStateBase* previousState = nullptr;
	// Boolean to check whether the player is in the option menu
	bool optionMenu = false;
	// Bool for if the game is still running
	bool isRunning = false;

private:
	StateMachine() = default;
	~StateMachine() = default;

	StateMachine(const StateMachine&) = delete;
	StateMachine& operator=(const StateMachine&) = delete;
};