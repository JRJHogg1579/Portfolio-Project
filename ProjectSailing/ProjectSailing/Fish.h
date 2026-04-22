#pragma once
#include "GameObject.h"

class Fish : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* msh, Shader* sha);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;
	void SetSunPos(glm::vec3* pos) { sunPos = pos; };
	void SetDirection(glm::vec3 dir) { direction = dir; };
	void Collect();
	void Spawn(glm::vec3 pos, glm::vec3 dir);
	bool GetCollected() { return collected; };
private:
	void CalcRotation();

	Shader* shader = nullptr;

	glm::vec3 direction;
	glm::vec3* sunPos;
	float counter = 0.0f;

	bool collected = false;
	bool revCount = false;
};

