#include "Fish.h"

void Fish::Initialise(Transform* trans, Mesh* msh, Shader* sha)
{
	transform = trans;
	shader = sha;
	mesh = msh;
}

void Fish::Draw(Camera* camera)
{
	shader->Bind();
	shader->Update(*transform, *camera);
	shader->setFloat("counter", counter);
	shader->setVec3("sunPos", *sunPos);
	shader->setMat4("modelMatrix", transform->GetModel());

	mesh->draw();
}

void Fish::Update(float dt)
{
	// Rotate the fish vertices by counter to make it flap 
	if (revCount)
	{
		counter -= dt * 3.0f;
	}
	else
	{
		counter += dt * 3.0f;
	}

	if (!revCount && counter >= 0.2f)
	{
		revCount = true;
	}
	else if (revCount && counter <= -0.2f)
	{
		revCount = false;
	}

	if (!collected)
	{
		transform->SetPos(*transform->GetPos() - direction * dt * 100.0f);
	}

	CalcRotation();

}

void Fish::Cleanup()
{
	delete transform;
	transform = nullptr;
}

void Fish::Collect()
{
	renderEnabled = false;
	updateEnabled = false;
	collected = true;
}

void Fish::Spawn(glm::vec3 pos, glm::vec3 dir)
{
	renderEnabled = true;
	updateEnabled = true;
	collected = false;

	transform->SetPos(pos);
	direction = dir;
}

void Fish::CalcRotation()
{
	glm::vec2 forward = -glm::normalize(glm::vec2(cos(transform->GetRot()->x) * sin(-transform->GetRot()->y), (cos(transform->GetRot()->x) * cos(-transform->GetRot()->y))));

	glm::vec2 dir = glm::vec2(direction.x, direction.z);

	float angle = glm::acos((dot(forward, dir)));

	if (glm::dot(-glm::normalize(glm::vec2(cos(transform->GetRot()->x) * sin(-transform->GetRot()->y), (cos(transform->GetRot()->x) * cos(-transform->GetRot()->y)))), dir) < 0)
	{
		angle = -angle;
	}

	transform->SetRot(glm::vec3(0, angle, 0));
}