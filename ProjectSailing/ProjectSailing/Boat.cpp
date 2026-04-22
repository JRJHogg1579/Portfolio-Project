#include "Boat.h"

void Boat::Initialise(Transform* trans, Mesh* mesh1, Mesh* mesh2, Mesh* mesh3, Shader* sha, Texture* tex, Texture* tex2, Water* wate)
{
	mesh = mesh1;
	mastMesh = mesh2;
	tillerMesh = mesh3;

	boatShader = sha;

	woodTexture = tex;
	clothTexture = tex2;

	water = wate;

	transform = trans;

	mastMesh = mesh2;

	mastTransform = new Transform(*transform);
}

void Boat::Draw(Camera* camera)
{
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
	boatShader->Bind();
	boatShader->Update(*transform, *camera);

	boatShader->setMat4("modelMatrix", transform->GetModel());
	boatShader->setFloat("forwardy", forwardy);
	boatShader->setFloat("roty", roty);
	boatShader->setVec3("forwardVec", forward);
	boatShader->setVec3("tpos", *transform->GetPos());
	boatShader->setVec3("sunPos", *sunPos);
	boatShader->setBool("mast", false);
	boatShader->setBool("anchored", anchored);
	boatShader->setFloat("mrot", 0.0f);

	GLuint t0L = glGetUniformLocation(woodTexture->getID(), "wood"); //texture 1 location
	GLuint t1L = glGetUniformLocation(woodTexture->getID(), "cloth"); //texture 1 location

	glActiveTexture(GL_TEXTURE0); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, woodTexture->getID());
	glUniform1i(t0L, 0);

	glActiveTexture(GL_TEXTURE1); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, clothTexture->getID());
	glUniform1i(t1L, 1);

	mesh->draw();

	boatShader->Update(*mastTransform, *camera);

	boatShader->setMat4("modelMatrix", mastTransform->GetModel());
	boatShader->setFloat("forwardy", forwardy);
	boatShader->setFloat("roty", roty);
	boatShader->setVec3("forwardVec", forward);
	boatShader->setVec3("tpos", *transform->GetPos());
	boatShader->setVec3("sunPos", *sunPos);
	boatShader->setBool("mast", true);
	boatShader->setBool("anchored", anchored);
	boatShader->setFloat("mrot", mastRot);

	mastMesh->draw();
	glDisable(GL_BLEND);
}

void Boat::Update(float dt)
{

	// lock the mast rotation
	if (mastRot > 3.14 / 2)
	{
		mastRot = 3.14 / 2;
	}
	else if (mastRot < -3.14 / 2)
	{
		mastRot = -3.14 / 2;
	}

	// move the boat forward
	transform->SetPos(*transform->GetPos() + (velocity * dt));


	// Set the boat to the water height and the mast to the correct position on the boat
	transform->SetPos(glm::vec3(transform->GetPos()->x, water->GetWaterHeightAt(glm::vec2(transform->GetPos()->x - water->GetPosition()->x, transform->GetPos()->z - water->GetPosition()->z)) + 1, transform->GetPos()->z));
	mastTransform->SetPos(*transform->GetPos());

	// calculate a forward vector for the bobbing (this is kinda scuffed but mostly works)
	forward = glm::normalize(glm::vec3(cos(transform->GetRot()->x) * sin(transform->GetRot()->y), -sin(transform->GetRot()->x), cos(transform->GetRot()->x) * cos(transform->GetRot()->y)));

	// y for rotating the boat when bobbing
	float forwardy = water->GetWaterHeightAt(glm::vec2(transform->GetPos()->x + (forward.x * 3) - water->GetPosition()->x, transform->GetPos()->z + (forward.z * 3) - water->GetPosition()->z)) + 1;

	// Second forward vector using the shader rotation for doing physics
	forward2 = -glm::normalize(glm::vec3(cos(transform->GetRot()->x) * sin(-roty), -sin(transform->GetRot()->x), (cos(transform->GetRot()->x) * cos(-roty))));


	if (!anchored && !rowingMode)
	{

		// forward and right vectors for the mast
		mastForward = glm::normalize(glm::vec3(cos(mastTransform->GetRot()->x) * -sin(mastRot + -roty), -sin(mastTransform->GetRot()->x), cos(mastTransform->GetRot()->x) * -cos(mastRot + -roty)));
		mastRight = glm::cross(glm::vec3(0, 1, 0), mastForward);

		// calculate the amount of wind hitting the sail
		float windamout = glm::dot(mastRight, windDirection) * windSpeed;

		// normalize the amount of wind hititng the sail
		if (windamout < 0)
		{
			windamout = -windamout;
		}

		// if the mast is facing into the wind reverse it so that it pushes the boat backwards
		if (dot(mastForward, windDirection) < 0)
		{
			windamout = -windamout;
		}

		// Reflect the wind direction against the sail and reverse it to use as
		// a coefficient of drag
		glm::vec3 reflectedwind = -glm::reflect(windDirection, mastRight);


		// Push the boat in the direction of the wind
		velocity += windDirection * 0.01f;

		// increase velocity by the forward vector modified by it's dot product with the 
		// coefficient of drag
		velocity += forward2 * dot(reflectedwind, forward2) * 0.02f;

		// cap the max velocity of the boat
		if (glm::length(velocity) >= 25.0f)
		{
			velocity = glm::normalize(velocity) * 25.0f;
		}

		// the speed is equal to the magnitude of the velocity,
		// multiply it by the dot of velocity and forward so get a negative number 
		// when moving backwards
		speed = dot(glm::normalize(velocity), forward2) * glm::length(velocity);

	}
	else if (rowingMode)
	{
		velocity = forward2;
	}
	else
	{
		// if the boat is anchored then stop it
		speed = 0.0f;
		velocity = glm::vec3(0, 0, 0);
	}	
}

void Boat::Cleanup()
{

}
