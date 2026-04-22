#pragma once

#include <glm/glm.hpp>
#include <glm/gtx/transform.hpp>
#include <iostream>

struct Camera
{
public:

	void InitCamera(const glm::vec3& pos, float fov, float aspect, float nearClip, float farClip);
	void MoveForward(float amt);
	void MoveRight(float amt);
	void MoveUp(float amt);
	void MouseLook(float mx, float my);
	void Update();

	// Getters
	glm::vec3 GetPos() { return pos; };
	inline glm::mat4 GetViewProjection() const { return projection * glm::lookAt(pos, pos + forward, up); };
	inline glm::mat4 GetProjection() const { return projection; };
	inline glm::mat4 GetView() const { return glm::lookAt(pos, pos + forward, up); };
	inline glm::vec3 GetRightVec() { return normalize(right); };
	inline glm::vec3 GetForwardVec() { return normalize(forward); };

	// Setters
	void SetPos(glm::vec3 position) { pos = position; };
	void SetLook(glm::vec3 modelPos) { forward = glm::vec3(glm::normalize(modelPos - pos)); };



	glm::mat4 projection;
	glm::vec3 pos;
	glm::vec3 forward;
	glm::vec3 up;
	glm::vec3 right;
};

