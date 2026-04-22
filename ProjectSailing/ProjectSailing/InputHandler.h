#pragma once
#include <Windows.h>
#include <glm/glm.hpp>
#include <SDL/SDL.h>
#include "Display.h"
#include "StateMachine.h"
#include "Camera.h"
#include "OptionManager.h"
#include "RenderManager.h"

enum MouseButton
{
	M_LEFT,
	M_RIGHT,
	M_MIDDLE
};

struct Mouse
{
	int x, y;
	bool left = false, right = false, middle = false;
};

enum Key
{
	NONE,
	SPACE,
	ENTER,
	ESCAPE,
	W,
	A,
	S,
	D,
	LEFT,
	RIGHT,
	UP,
	DOWN,
	SHIFT,
	Q,
	E,
	C,
	F,
	F1,
	F2,
	ONE,
	TWO
};

class InputHandler
{
public:
	static InputHandler& GetInstance(); // Singleton instance 

	void Initialise();

	void Update();
	//Key GetKeyDown();
	bool IsKeyDown(Key k);
	int GetDeltaMouseX();
	int GetDeltaMouseY();
	void SetMousePos(int ix, int iy);
	int* GetDeltaMouseX(bool b);
	int* GetDeltaMouseY(bool b);
	void SetDeltaMouseX(int x);
	void SetDeltaMouseY(int y);
	glm::vec2 GetMouseScreenPos();
	bool IsMouseDown(MouseButton button);
	void SetMouseLook(bool b) { mouseLook = b; }
	void SetCursorVisibility(bool set) { SDL_ShowCursor(set); }

private:
	InputHandler() = default;
	~InputHandler() = default;

	InputHandler(const InputHandler&) = delete;
	InputHandler& operator=(const InputHandler&) = delete;


	Key keyDown;
	Mouse mouse;
	int DeltaMouseX, DeltaMouseY;
	glm::vec2 mouseScreenPos;
	bool mouseLook = false;
	OptionManager* optionManager = nullptr;
	RenderManager* renderManager = nullptr;
	StateMachine* stateMachine = nullptr;
};
