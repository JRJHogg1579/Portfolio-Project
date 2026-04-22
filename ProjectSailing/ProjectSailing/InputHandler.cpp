#include "InputHandler.h"

InputHandler& InputHandler::GetInstance() {
	static InputHandler instance;
	return instance;
}

void InputHandler::Initialise()
{
	optionManager = &OptionManager::GetInstance();
	renderManager = &RenderManager::GetInstance();
	stateMachine = &StateMachine::GetInstance();
}

void InputHandler::Update()
{
	// Mouse events
	SDL_Event evnt;
	while (SDL_PollEvent(&evnt)) //get and process events
	{
		if (SDL_GetKeyboardFocus())
		{
			switch (evnt.type)
			{
			case SDL_QUIT:
				stateMachine->isRunning = false;
				break;
			}
			if (evnt.type == SDL_MOUSEMOTION)
			{
				SDL_GetMouseState(GetDeltaMouseX(true), GetDeltaMouseY(true));

				SetDeltaMouseX(GetDeltaMouseX() - optionManager->GetResolution().x / 2);
				SetDeltaMouseY(GetDeltaMouseY() - optionManager->GetResolution().y / 2);

				if (mouseLook)
				{
					renderManager->GetPlayerCamera()->MouseLook(GetDeltaMouseX(), GetDeltaMouseY());

					SDL_WarpMouseInWindow(renderManager->GetDisplay()->GetWindow(), optionManager->GetResolution().x / 2, optionManager->GetResolution().y / 2);
				}
			}


			if (evnt.type == SDL_MOUSEBUTTONDOWN)
			{
				if (evnt.button.button == SDL_BUTTON_LEFT)
				{
					mouse.left = true;
				}
			}
			if (evnt.type == SDL_MOUSEBUTTONUP)
			{
				if (evnt.button.button == SDL_BUTTON_LEFT)
				{
					mouse.left = false;
				}
			}
		}
	}

	if (IsKeyDown(ESCAPE))
	{
		//stateMachine->isRunning = false;
	}
}



bool InputHandler::IsKeyDown(Key k)
{
	switch (k)
	{
  	case SPACE:
		if (GetKeyState(0x20) & 0x8000)
		{
			return true;
		}
		break;

	case ENTER:
		// Enter key
		if (GetKeyState(0x0D) & 0x8000)
		{
			return true;
		}
		break;

	case ESCAPE:
		// Escape key
		if (GetKeyState(0x1B) & 0x8000)
		{
			return true;
		}
		break;

	case W:
		// W key
		if (GetKeyState(0x57) & 0x8000)
		{
			return true;
		}
		break;

	case A:
		// A key
		if (GetKeyState(0x41) & 0x8000)
		{
			return true;
		}
		break;

	case S:
		// S key
		if (GetKeyState(0x53) & 0x8000)
		{
			return true;
		}
		break;

	case D:
		// D key
		if (GetKeyState(0x44) & 0x8000)
		{
			return true;
		}
		break;

	case LEFT:
		// Left key
		if (GetKeyState(0x25) & 0x8000)
		{
			return true;
		}
		break;

	case RIGHT:
		// Right key
		if (GetKeyState(0x27) & 0x8000)
		{
			return true;
		}
		break;

	case UP:
		// Up key
		if (GetKeyState(0x26) & 0x8000)
		{
			return true;
		}
		break;

	case DOWN:
		// Down key
		if (GetKeyState(0x28) & 0x8000)
		{
			return true;
		}
		break;
	case SHIFT:
		// Shift key
		if (GetKeyState(0xA0) & 0x8000 || GetKeyState(0xA1) & 0x8000)
		{
			return true;
		}
		break;
	case C:
		// C key
		if (GetKeyState(0x43) & 0x8000)
		{
			return true;
		}
		break;
	case Q:
		// Q key
		if (GetKeyState(0x51) & 0x8000)
		{
			return true;
		}
		break;
	case E:
		// E key
		if (GetKeyState(0x45) & 0x8000)
		{
			return true;
		}
		break;
	case F:
		// F key
		if (GetKeyState(0x46) & 0x8000)
		{
			return true;
		}
		break;
	case F1:
		// F key
		if (GetKeyState(0x70) & 0x8000)
		{
			return true;
		}
		break;

	case F2:
		// F key
		if (GetKeyState(0x71) & 0x8000)
		{
			return true;
		}
		break;

	case ONE:
		// 1 key
		if (GetKeyState(0x31) & 0x8000)
		{
			return true;
		}
		break;
			
	case TWO:
		// 2 key
		if (GetKeyState(0x32) & 0x8000)
		{
			return true;
		}
		break;

	default:
		return false;
		break;
	}
	return false;
}

int InputHandler::GetDeltaMouseX()
{
	return DeltaMouseX;
}

int InputHandler::GetDeltaMouseY()
{
	return DeltaMouseY;
}

int *InputHandler::GetDeltaMouseX(bool b)
{
	return &DeltaMouseX;
}

int *InputHandler::GetDeltaMouseY(bool b)
{
	return &DeltaMouseY;
}

void InputHandler::SetDeltaMouseX(int x)
{
	DeltaMouseX = x;
}

void InputHandler::SetDeltaMouseY(int y)
{
	DeltaMouseY = y;
}

void InputHandler::SetMousePos(int ix, int iy)
{
	mouse.x = ix;
	mouse.y = iy;
}

glm::vec2 InputHandler::GetMouseScreenPos()
{
	int mousex, mousey;
	SDL_GetMouseState(&mousex, &mousey);

	return glm::vec2(mousex, mousey);
}

bool InputHandler::IsMouseDown(MouseButton button)
{
	switch (button)
	{
	case M_LEFT:
		if (mouse.left)
		{
			//mouse.left = false;
			return true;
		}
		else
		{
			return false;
		}
		break;
	case M_RIGHT:
		return mouse.right;
		break;
	case M_MIDDLE:
		return mouse.middle;
		break;
	}
}