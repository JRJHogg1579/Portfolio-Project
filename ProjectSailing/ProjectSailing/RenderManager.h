#pragma once
#include "ObjectManager.h"
#include "Camera.h"
#include "Display.h"
#include "ResourceManager.h"
#include "OptionManager.h"
#include "FrameBuffer.h"
#include "StateMachine.h"

class RenderManager
{
public:
	static RenderManager& GetInstance(); // Singleton instance 

	void Initialise();
	void Render(float dt);
	void RenderObjects();
	void RenderUI();
	void RenderOptions();

	void SetUiEnabled(bool state) { uiEnabled = state; };
	bool GetUiEnabled() { return uiEnabled; };

	Camera* GetUiCamera() { return uiCamera; };
	Camera* GetPlayerCamera() { return playerCamera; };

	Display* GetDisplay() { return display; };

	void SetWaterFBOEnabled(bool state) { waterFBOEnabled = state; }
private:
	RenderManager() = default;
	~RenderManager()
	{
		delete display;
		display = nullptr;

		delete playerCamera;
		playerCamera = nullptr;

		delete uiCamera;
		uiCamera = nullptr;

		uiFbo->CleanUp();
		delete uiFbo;
		uiFbo = nullptr;

		sceneFbo->CleanUp();
		delete sceneFbo;
		sceneFbo = nullptr;
	}

	RenderManager(const RenderManager&) = delete;
	RenderManager& operator=(const RenderManager&) = delete;

	ObjectManager* objectManager = nullptr;
	OptionManager* optionManager = nullptr;
	ResourceManager* resourceManager = nullptr;
	StateMachine* stateMachine = nullptr;

	Display* display = nullptr;

	Camera* playerCamera = nullptr;
	Camera* uiCamera = nullptr;

	float timeSinceLastRender = 0.0f;

	FrameBuffer* uiFbo = nullptr;
	FrameBuffer* sceneFbo = nullptr;
	FrameBuffer* backgroundFbo = nullptr;
	FrameBuffer* waterFbo = nullptr;

	bool waterFBOEnabled = false;

	bool uiEnabled = true;

};