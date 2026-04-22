#include "BowlingBall.h"

void BowlingBall::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, Texture* tex3, unsigned int skyboxid)
{
	mesh = msh;
	shader = sha;
	skyboxID = skyboxid;
	transform = trans;

	// Randomly pick between the 3 bowling ball textures
	int r = rand() % 3;

	switch (r)
	{
	case 0:
		texture = tex1;
		break;
	case 1:
		texture = tex2;
		break;
	case 2:
		texture = tex3;
		break;
	}
}

void BowlingBall::Update(float dt)
{
	// Iterate the explosion timer if the bowling ball has exploded
	if (exploded)
	{
		explosionTimer += dt;
	}

	// Move the ball by it's forward vector
	transform->SetPos(*transform->GetPos() + (forward * dt * 0.1f));

	// Iterate the timer to make the ball roll
	rollingTimer += dt / 100;
	
	// Reset it if it gets past 360 degrees
	if (rollingTimer >= (2 * 3.14))
	{
		rollingTimer = 0;
	}
}

void BowlingBall::Draw(Camera* camera)
{
	shader->Bind();
	shader->Update(*transform, *camera);
	shader->setMat4("model", transform->GetModel());
	shader->setVec3("cameraPos", camera->GetPos());
	shader->setFloat("explosionTimer", explosionTimer);
	shader->setInt("rd", rotationDirection);
	shader->setFloat("timer", rollingTimer);
	shader->setVec3("lightPos", lightPos);

	GLuint t1L = glGetUniformLocation(texture->getID(), "BowlingPin"); //texture 1 location
	GLuint t2L = glGetUniformLocation(skyboxID, "SkyBox"); //texture 2 location

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, texture->getID());
	glUniform1i(t1L, 1);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_CUBE_MAP, skyboxID);
	glUniform1i(t2L, 2);

	mesh->draw();
}

void BowlingBall::Cleanup()
{
	delete transform;
	transform = nullptr;
}

void BowlingBall::Explode()
{
	exploded = true;
}