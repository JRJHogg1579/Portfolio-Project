#pragma once
#include "OptionsState.h"
#include "Tree.h"
#include "Sun.h"
#include "Boat.h"
#include <sstream>
#include <iomanip>
#include "Icon.h"
#include "Island.h"
#include "Ball.h"
#include "FishingRod.h"
#include "Fish.h"

enum PLAYERSTATE
{
	FREECAM,
	SWIMMING,
	WALKING,
	FALLING,
	SAILING
};

class SailingState : public GameStateBase
{
public:
	void Initialise() override;
	void Update(float dt) override;
	void Cleanup() override;

private:
	void SaveGame();
	void LoadGame();

	void CalcWindArrow();

	void HandleInput(float dt);
	void UpdateTimers(float dt);
	void UpdateBoatUI();
	void ChangeWindDirection();
	void UpdateWindDirection();
	void UpdatePlayerMovement(float dt);
	void UpdatePlayerWalkingHeight(Island* terrain, float dt);

	StateMachine* stateMachine = nullptr;
	InputHandler* inputHandler = nullptr;
	RenderManager* renderManager = nullptr;
	RuntimeManager* runtimeManager = nullptr;
	ResourceManager* resourceManager = nullptr;
	ObjectManager* objectManager = nullptr;
	OptionManager* optionManager = nullptr;

	Sun* sun = nullptr;
	Water* water = nullptr;
	Boat* boat = nullptr;
	Island* island = nullptr;

	TextField* speedUi = nullptr;
	TextField* exitUi = nullptr;
	TextField* rowingUi = nullptr;
	TextField* anchorUi = nullptr;
	TextField* boatPrompt = nullptr;
	TextField* scoreUi = nullptr;
	Icon* windIcon = nullptr;
	FishingRod* rod = nullptr;
	Fish* fish = nullptr;

	float playerSpeed = 100.0f;

	bool freeMove = false;
	bool fishing = false;
	bool saved = false;

	PLAYERSTATE playerState = SWIMMING;

	float boatmodeCooldown = 0.0f;
	float anchorCooldown = 0.0f;
	float rowingCooldown = 0.0f;
	float windChangeCooldown = 0.0f;
	float windChangeCooldownMax = 1.5f;
	float fishingStateCooldown = 0.0f;

	glm::vec3 desWindDirection;
	glm::vec3 windDirection;

	glm::vec3 playerVel;

	float r = 0;

	int score = 0;
};

