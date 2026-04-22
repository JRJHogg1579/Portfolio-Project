#pragma once
#include "glm/common.hpp"
class OptionManager
{
	// Manager for player settings
public:
	static OptionManager& GetInstance();
	
	void Initialise();

	void SetResolution(glm::vec2 res) { displayResolution = res; };
	glm::vec2 GetResolution() { return displayResolution; };

	void SetFullscreen(bool state) { fullscreen = state; };
	bool GetFullscreen() { return fullscreen; };

	void SetBorderless(bool state) { borderless = state; };
	bool GetBorderless() { return borderless; };

	void SetFOV(float value) { fov = value; };
	float GetFOV() { return fov; };

	void SetRenderDistance(float dist) { renderDistance = dist; };
	float GetRenderDistance() { return renderDistance; };

	void SetFrameRateCapped(bool state) { frameRateCapped = state; };
	bool GetFrameRateCapped() { return frameRateCapped; };
	
	void SetDesFrameRate(float value) { desFrameRate = value; };
	float GetDesFrameRate() { return desFrameRate; };

	void SetNewGame(bool state) { newGame = state; };
	bool GetNewGame() { return newGame; };


private:
	OptionManager() = default;
	~OptionManager() = default;

	OptionManager(const OptionManager&) = delete;
	OptionManager& operator=(const OptionManager&) = delete;



	// Display settings
	glm::vec2 displayResolution = glm::vec2(1920, 1080);
	bool fullscreen = false;
	bool borderless = false;
	float fov = 90.0f;
	float renderDistance = 1000.0f;
	float desFrameRate = 0.016;
	bool frameRateCapped = true;

	bool newGame = true;
};

