#include "Camera.h"

void Camera::InitCamera(const glm::vec3& pos, float fov, float aspect, float nearClip, float farClip)
{
	this->pos = pos;
	this->forward = glm::vec3(0.0f, 0.0f, 1.0f);
	this->up = glm::vec3(0.0f, 1.0f, 0.0f);
	this->projection = glm::perspective(fov, aspect, nearClip, farClip);
}

void Camera::MoveForward(float amt)
{
	pos += forward * amt;
}

void Camera::MoveRight(float amt)
{
	pos += right * amt;
}

void Camera::MoveUp(float amt)
{
	pos += up * amt;
}

void Camera::MouseLook(float mx, float my)
{
	forward = glm::normalize(forward + (right * (mx / -1000)) + (up * (my / -1000)));

	if (forward.y > 0.99)
	{
		forward.y = 0.99;
	}
	else if (forward.y < -0.99)
	{
		forward.y = -0.99;
	}
}

void Camera::Update()
{
	right = glm::cross(glm::vec3(0, 1, 0), forward);
	up = glm::cross(forward, right);
}