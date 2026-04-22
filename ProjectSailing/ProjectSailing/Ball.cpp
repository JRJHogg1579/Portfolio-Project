#include "Ball.h"

void Ball::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex)
{
	texture = tex;
	shader = sha;
	transform = trans;
	mesh = msh;

}

void Ball::Draw(Camera* camera)
{
	shader->Bind();
	shader->Update(*transform, *camera);

	GLuint t0L = glGetUniformLocation(texture->getID(), "diffuse"); //texture 1 location

	glActiveTexture(GL_TEXTURE0); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, texture->getID());
	glUniform1i(t0L, 0);
	mesh->draw();
}

void Ball::Update(float dt)
{
}