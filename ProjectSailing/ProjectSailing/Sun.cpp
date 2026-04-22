#include "Sun.h"

void Sun::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex)
{
	transform = trans;
	mesh = msh;
	shader = sha;
	texture = tex;
}

void Sun::Draw(Camera* camera)
{	

	shader->Bind();
	shader->Update(*transform, *camera);

	GLuint t1L = glGetUniformLocation(shader->GetID(), "diffuse"); //texture 1 location

	glActiveTexture(GL_TEXTURE0); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, texture->getID());
	glUniform1i(t1L, 0);

	mesh->draw();


}

void Sun::Update(float dt)
{
	// Rotate the sun in a circle around the map
	transform->SetPos(glm::vec3(orbitalRadius * cos(counter) + 100, orbitalRadius * sin(counter), RenderManager::GetInstance().GetPlayerCamera()->GetPos().z));

	counter += (dt * 6.283185f / 300);

	if (counter >= (2 * 3.1415926535))
	{
		counter = 0;
	}
}

void Sun::Cleanup()
{
	delete transform;
	transform = nullptr;
}
