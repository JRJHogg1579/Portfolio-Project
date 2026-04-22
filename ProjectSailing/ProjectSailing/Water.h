#pragma once
#include "GameObject.h"

class Water : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* mesh, Shader* sha, Texture* tex, Camera* cam);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;
	void SetFreq(float f) { freq = f; };
	void SetAmp(float a) { amp = a; };
	float GetFreq() { return freq; };
	float GetAmp() { return amp; };
	void SetSunPos(glm::vec3* spos) { sunPos = spos; };
	float GetWaterHeightAt(glm::vec2 xz);
	float GetNormal(glm::vec2 xz);

private:
	Shader* shader;
	float counter = 0.0f;
	float freq = 0.9f;
	float amp = 0.32f;
	glm::vec3* sunPos = nullptr;
	Camera* camera;
};

