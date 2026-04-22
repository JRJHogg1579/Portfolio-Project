#include "MenuButton.h"


void MenuButton::Draw(Camera* camera)
{
	
	shader->Bind();
	shader->Update(*transform, *camera);
	shader->setBool("highlighted", highlighted);
	shader->setBool("clicked", clicked);


	DrawChars(camera);
}

void MenuButton::Update(float dt)
{
	glm::vec2 res = OptionManager::GetInstance().GetResolution();
	InputHandler* inputHandler = &InputHandler::GetInstance();
	Camera* camera = RenderManager::GetInstance().GetUiCamera();

	// get the screen position of two opposing corners of the button
	glm::vec3 point1 = glm::project(glm::vec3(transform->GetPos()->x, transform->GetPos()->y, transform->GetPos()->z), camera->GetView(), camera->GetProjection(), glm::vec4(0, 0, res.x, res.y));
	glm::vec3 point2 = glm::project(glm::vec3(transform->GetPos()->x + (transform->GetScale()->x * chars.size()), transform->GetPos()->y + transform->GetScale()->y, transform->GetPos()->z), camera->GetView(), camera->GetProjection(), glm::vec4(0, 0, res.x, res.y));


	// check if the mouse is inside of the box (y is flipped with glm project)
	if (inputHandler->GetMouseScreenPos().x > point1.x && inputHandler->GetMouseScreenPos().x < point2.x && inputHandler->GetMouseScreenPos().y < res.y - point1.y && inputHandler->GetMouseScreenPos().y > res.y - point2.y)
	{
		highlighted = true;
	}
	else
	{
		highlighted = false;
	}

	// check if the player has clicked on the button
	if (highlighted && inputHandler->IsMouseDown(M_LEFT))
	{
		clicked = true;
	}
	else
	{
		clicked = false;
	}
}			