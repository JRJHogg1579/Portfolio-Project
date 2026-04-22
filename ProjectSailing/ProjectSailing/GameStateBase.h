#pragma once


// Virtual class to act as base to the game state classes
class GameStateBase abstract
{
public:
	// State functions
	virtual void Initialise() abstract;
	virtual void Update(float dt) abstract;
	virtual void Cleanup() abstract;
};