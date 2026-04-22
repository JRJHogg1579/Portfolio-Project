#pragma once
#include <vector>
#include <GL\glew.h>
#include "stb_image.h"
#include "Shader.h"
#include <iostream>
#include "Camera.h"
#include "GameObject.h"

class Skybox
{
public:
	void Initialise(Shader* sha);
	void Draw(Camera* camera);
	bool IsRenderEnabled() { return renderEnabled; };
	void SetRenderEnabled(bool state) { renderEnabled = state; };
	void Update(float dt);
	void SetSun(GameObject* s) { sun = s; };

	unsigned int textureID;
	unsigned int texture2ID;
	unsigned int skyboxVAO;
	unsigned int skyboxVBO;

private:
	Shader* shader = nullptr;
	bool renderEnabled = false;
	float counter = 0.0f;

	GameObject* sun = nullptr;
};
