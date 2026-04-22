#include "Water.h"

void Water::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex, Camera* cam)
{
	transform = trans;
	mesh = msh;
	shader = sha;
	camera = cam;
}

void Water::Draw(Camera* camera)
{
	shader->Bind();

	Transform modTrans(*transform);

	for (int i = 0; i < 10; i++)
	{
		for (int j = 0; j < 10; j++)
		{
			modTrans.SetPos(*transform->GetPos() + glm::vec3(i * 100, 0, j * 100));

			shader->Update(modTrans, *camera);
			shader->setFloat("counter", counter);
			shader->setVec3("offset", glm::vec3(i * 100, 0, j * 100));
			shader->setVec3("sunPos", *sunPos);
			shader->setVec3("camPos", camera->GetPos());
			shader->setFloat("amp", amp);
			shader->setFloat("freq", freq);
			mesh->draw();
		}
	}


}

void Water::Update(float dt)
{
	counter += (dt * 6.283185f);

	if (counter >= (10000 * 3.1415926535))
	{
		counter = 0;
	}

	transform->SetPos(glm::vec3(camera->GetPos().x - 550.0f, 0, camera->GetPos().z - 550.0f));
	
}

void Water::Cleanup()
{

}

float Water::GetWaterHeightAt(glm::vec2 xz)
{
	glm::vec3 pos = glm::vec3(xz.x, 0, xz.y);

	float ytheta = (counter + pos.x) * freq;
	float ztheta = (counter + pos.z) * freq * 2;

	pos.y += amp * sin(ytheta + ztheta);

	return pos.y;
}

float Water::GetNormal(glm::vec2(xz))
{
	glm::vec3 normal;
	glm::vec3 pos = glm::vec3(xz.x, 0, xz.y);

	float ytheta = (counter + pos.x) * freq;
	float ztheta = (counter + pos.z) * freq * 2;

	pos.y += amp * sin(ytheta + ztheta);

	float xtheta = (counter + pos.z);
	pos.x += sin(xtheta);

	float tx = cos(xtheta) / sqrt(pow(cos(xtheta), 2));

	/*if (tx < 0)
	{
		tx = -tx;
	}*/

	float ty = cos(ytheta + ztheta) / sqrt(pow(cos(ytheta + ztheta), 2));

	normal = glm::normalize(glm::vec3(ty, -tx, 1));

	return tx;
}