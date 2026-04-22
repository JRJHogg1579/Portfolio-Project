#pragma once
#include "Water.h"
class Boat : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* mesh1, Mesh* mesh2, Mesh* mesh3, Shader* sha, Texture* tex, Texture* tex2, Water* water);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;
	void SetWindDirection(glm::vec3 dir) { windDirection = dir; };
	void SetWindSpeed(float s) { windSpeed = s; };
	void RotateMastCW(float dt) { mastRot -= 1.0f * dt; };
	void RotateMastCCW(float dt) { mastRot += 1.0f * dt; };
	void SteerLeft(float dt) { roty -= 1.0f * dt; };
	void SteerRight(float dt) { roty += 1.0f * dt; };
	glm::vec3 GetForward2() { return glm::normalize(forward2); };
	glm::vec3 GetForward() { return  glm::normalize(forward); };
	float GetSpeed() { return speed; };
	void SetAnchored(bool state) { anchored = state; };
	void SetRowing(bool state) { rowingMode = state; };
	bool GetAnchored() { return anchored; };
	bool GetRowing() { return rowingMode; };
	void SetSunPos(glm::vec3* pos) { sunPos = pos; };
	// stuff for debugging
	//glm::vec3 getvel() { return *transform->GetPos() + velocity; };
	//glm::vec3 getr() { return *mastTransform->GetPos() + forward2 * 4.0f + mastRight; };
	//glm::vec3 getmf() { return *mastTransform->GetPos() + forward2 * 4.0f + mastForward; };
	//glm::vec3 getf() { return *transform->GetPos() + forward2; };

private:
	Mesh* mastMesh = nullptr;
	Mesh* tillerMesh = nullptr;
	Shader* boatShader = nullptr;
	Shader* SailShader = nullptr;

	Transform* mastTransform = nullptr;

	Texture* woodTexture = nullptr;
	Texture* clothTexture = nullptr;

	Water* water;

	glm::vec3 forward;
	glm::vec3 forward2;
	glm::vec3 up;

	glm::vec3 mastRight;
	glm::vec3 mastForward;

	float forwardy;

	float roty;
	float mastRot;
	float speed = 0.0f;
	float windSpeed = 1.0f;

	glm::vec3 velocity;
	glm::vec3 windDirection;
	glm::vec3* sunPos = nullptr;

	bool anchored = false;
	bool rowingMode = false;
};

