#include "FishingRod.h"

void FishingRod::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2)
{
	transform = trans;
	mesh = msh;
	woodTexture = tex1;;
	stringTexture = tex2;
	shader = sha;
}

void FishingRod::Draw(Camera* camera)
{

	shader->Bind();
	shader->Update(*transform, *camera);
	shader->setFloat("flex", -flex);

	GLuint t0L = glGetUniformLocation(woodTexture->getID(), "wood"); //texture 1 location
	GLuint t1L = glGetUniformLocation(woodTexture->getID(), "string"); //texture 1 location


	glActiveTexture(GL_TEXTURE0); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, woodTexture->getID());
	glUniform1i(t0L, 0);

	glActiveTexture(GL_TEXTURE1); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, stringTexture->getID());
	glUniform1i(t1L, 1);

	mesh->draw();
}

void FishingRod::Update(float dt)
{
	// Rotate the rod and change the flex amount for the shader
	switch (aniState)
	{
	case CASTING1:

		transform->SetRot(*transform->GetRot() + glm::vec3(dt * 2.0f, 0, 0));

		flex = sin(transform->GetRot()->x / 0.785f);


		if (transform->GetRot()->x >= 0.785f)
		{
			aniState = CASTING2;
		}

		break;

	case CASTING2:

		transform->SetRot(*transform->GetRot() - glm::vec3(dt * 8.0f , 0, 0));

		flex = -sin(transform->GetRot()->x / -1.57f);

		if (transform->GetRot()->x <= -1.57f)
		{
			aniState = WAITING;

			wiggle = -1.57f;
		}

		break;
		
	case WAITING:

		if (wiggle < 2 * 3.14)
		{
			wiggle += dt * 4.0f * wiggle;

		}
		else
		{
			wiggle = 2 * 3.14;
		}
		flex = sin(wiggle) / wiggle;

		// Increase the bite timer
		// every second there is a 1/10 chance for a bite
		biteTimer += dt;
		if (biteTimer >= 1.0f)
		{
			biteTimer = 0.0f;
			int c = rand() % 10;

			if (c == 0)
			{
				aniState = BITE;
			}
		}

		break;

	case REELING1:

		transform->SetRot(*transform->GetRot() + glm::vec3(dt * 4.0f, 0, 0));

		flex = -cos(transform->GetRot()->x / 0.785f);

		if (transform->GetRot()->x >= 0.785f)
		{
			aniState = REELING2;
			flex = 0;
		}

		break;

	case REELING2:

		transform->SetRot(*transform->GetRot() - glm::vec3(dt * 2.0f, 0, 0));

		if (transform->GetRot()->x <= 0)
		{
			transform->SetRot(glm::vec3(0, 0, 0));
			aniState = NO_ANI;
		}

		break;

	case BITE:
	{
		catchTimer += dt;

		if (catchTimer >= 0.5f)
		{
			aniState = WAITING;
			flex = 0.0f;
			catchTimer = 0.0f;
		}

		flex = sin(catchTimer * 2 * 3.14);

		break;
	}
	}
}

void FishingRod::Cleanup()
{

}

void FishingRod::Cast()
{
	aniState = CASTING1;
}

void FishingRod::Reel()
{
	aniState = REELING1;
}

