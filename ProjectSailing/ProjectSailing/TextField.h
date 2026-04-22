#pragma once
#include "TextChar.h"
#include "OptionManager.h"
class TextField : public GameObject
{
	using GameObject::GameObject;
public:
	void SetString(std::string s);
	void SetString(int s);
	void SetString(float s);
	void ChangeString(std::string s);
	virtual void Draw(Camera* camera);
	void Cleanup() override;
	void Initialise(Mesh* mesh, Shader* shader, Texture* texture, Transform* trans);
	void DrawChars(Camera* camera);
	void SetUIPos(glm::vec3 pos);
protected:
	std::string string;
	Shader* shader;
	Texture* texture;
	Mesh* mesh;

	std::vector<TextChar*> chars;
};

