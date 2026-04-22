#include "Icon.h"

void Icon::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex)
{
	transform = trans;
	mesh = msh;
	shader = sha;
	texture = tex;
}

void Icon::Draw(Camera* camera)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	shader->Bind();
	shader->Update(*transform, *camera);

	GLuint t0L = glGetUniformLocation(texture->getID(), "diffuse");

	glActiveTexture(GL_TEXTURE0); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, texture->getID());
	glUniform1i(t0L, 0);

	mesh->draw();
	glDisable(GL_BLEND);

}

void Icon::Update(float dt)
{

}

void Icon::Cleanup()
{
	delete transform;
	transform = nullptr;
}