#pragma once
#include "GameObject.h"

class Icon : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* mesh,Shader* sha, Texture* tex);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;

private:
	Shader* shader = nullptr;
	Texture* texture = nullptr;

};

