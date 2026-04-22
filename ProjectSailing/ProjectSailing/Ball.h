#pragma once
#include "GameObject.h"
class Ball : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* mesh, Shader* sha, Texture* tex);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void SetSkybox(unsigned int skyboxtextureid) { skyboxID = skyboxtextureid; }

	Shader *shader;

	float counter;
	unsigned int skyboxID;

	Texture* texture = nullptr;

};

