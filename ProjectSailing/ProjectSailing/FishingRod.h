#pragma once
#include "GameObject.h"

enum RODANISTATE
{
	NO_ANI,
	CASTING1,
	CASTING2,
	WAITING,
	REELING1,
	REELING2,
	BITE
};

class FishingRod : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;
	void Cast();
	void Reel();
	RODANISTATE GetRodAniState() { return aniState; };
private:
	float flex = 0.0f;

	Texture* woodTexture = nullptr;
	Texture* stringTexture = nullptr;
	Shader* shader = nullptr;


	RODANISTATE aniState = NO_ANI;

	float wiggle = 0.0f;
	float biteTimer = 0.0f;
	float catchTimer = 0.0f;
};

