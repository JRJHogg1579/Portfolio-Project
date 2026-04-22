#include "StateMachine.h"

StateMachine& StateMachine::GetInstance() {
	static StateMachine instance;
	return instance;
}

void StateMachine::Update(float dt)
{
	// If player enters the option menu, change states without deleting the old one
	if (currentState != nextState && previousState == currentState)
	{
		optionMenu = true;

		previousState = currentState;

		currentState = nextState;
		nextState->Initialise();
	}

	// If the player changes states to anything bar the option state
	else if (currentState != nextState)
	{
		currentState->Cleanup();
		if (currentState != nullptr)
		{
			delete currentState;
			currentState = nullptr;
		}

		// If in the options menu
		if (optionMenu == true)
		{
			// If the player returns to the state they were previously in from the options menu
			if (previousState == nullptr)
			{
				optionMenu = false;

				previousState = nullptr;
				currentState = nextState;
			}
			else // If the player moves to a different state
			{
				optionMenu = false;

				// Delete the previous state
				previousState->Cleanup();
				delete previousState;
				previousState = nullptr;

				// Initialise new state
				currentState = nextState;
				nextState->Initialise();
			}

		}

		// Otherwise set the new current state and initialise it
		else
		{
			currentState = nextState;
			nextState->Initialise();
		}

	}

	// If the player is not changing states update the current state
	else
		currentState->Update(dt);

}

void StateMachine::Initialise(GameStateBase* initialState)
{
	isRunning = true;

	// Initialise variables
	optionMenu = false;

	// Initialise the previous state to 0, this is only used when entering the options state
	previousState = nullptr;

	// Pass in the state to start on (splash state)
	currentState = initialState;

	// Set the pass state to be updated
	nextState = currentState;

	// Initialise the passed state
	currentState->Initialise();
}

void StateMachine::Cleanup()
{
	// Clean up the last state the machine was in
	currentState->Cleanup();

	// Delete the state pointers
	delete previousState;
	previousState = nullptr;

	if (nextState == currentState)
	{
		delete currentState;
		currentState = nullptr;
		nextState = nullptr;
	}
	else
	{
		delete currentState;
		currentState = nullptr;

		delete nextState;
		nextState = nullptr;
	}
}