#pragma once
#include "GameObject.h"
#include "FrameBuffer.h"

class TextChar
{
public:
	void SetChar(char c);
	void Draw(Camera* camera);
	void Cleanup();
	void Initialise(Mesh* mesh, Shader* shader, Texture* texture, Transform* trans);
	Transform* GetTransform() { return transform; };
private:
	char letter;
	std::vector<glm::vec2> uv;
	std::vector<glm::vec2> ruv;

	Transform* transform;

	Shader* shader;
	Texture* texture;
	Mesh* mesh;
};

