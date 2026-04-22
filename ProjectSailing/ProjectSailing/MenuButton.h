#pragma once
#include "TextField.h"
#include "glm/common.hpp"
#include "InputHandler.h"

class MenuButton : public TextField
{
	using TextField::TextField;
public:
	void Draw(Camera* camera) override;
	void Update(glm::vec2 mouseScreenPos, bool clicked, Camera* camera);
	void Update(float dt) override;

	bool GetClicked() { return clicked; }
	void SetClicked(bool state) { clicked = state; };
private:
	bool highlighted = false;
	bool clicked = false;
};

