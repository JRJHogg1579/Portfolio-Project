#pragma once
#include "GameObject.h"

class Canvas : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Texture* tex, Shader* sha);
	void Draw(Camera* camera) override;
	void ChangeTexture(Texture* tex) { texture = tex; };
	void Cleanup() override;

private:
	Texture* texture;
	Shader* shader;
	unsigned int quadVAO, quadVBO;
};

