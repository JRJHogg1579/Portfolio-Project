#pragma once
#include "GameObject.h"
#include "RenderManager.h"

class Sun : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* mesh, Shader* sha, Texture* tex);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;
	float GetCounter() { return counter; };
	void SetCounter(float c) {counter = c; };
private:
	float counter = 0, orbitalRadius = 800, aniCounter = 0;
	
	Shader* shader;
	Texture* texture;
};

