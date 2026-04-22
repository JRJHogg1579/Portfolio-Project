#pragma once
#include "GameObject.h"
#include "UBOManager.h"
#include <glm/gtc/type_ptr.hpp>  

struct Tree : public SOAGO
{
	using SOAGO::SOAGO;
public:

	void Initialise(Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2);
	void Update(int index, float dt) override;
	void Render(int index, Camera *camera) override;

private:

	Mesh* mesh;
	Shader* shader;
	Texture* texture1;
	Texture* texture2;

};

