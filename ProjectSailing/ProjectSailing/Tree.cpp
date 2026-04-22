#include "Tree.h"

void Tree::Initialise(Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2)
{
	mesh = msh;
	shader = sha;
	texture1 = tex1;
	texture2 = tex2;
	std::vector<float> vec(9);

	UBOManager::getInstance().createUBO("Matrices", sizeof(glm::mat4) * 3, 0);

	// Step 3: Populate UBO with Initial Data (Ensuring it's not garbage)
	glm::mat4 identity = glm::mat4(1.0f);
	UBOManager::getInstance().updateUBOData("Matrices", 0, glm::value_ptr(identity), sizeof(glm::mat4));
	UBOManager::getInstance().updateUBOData("Matrices", sizeof(glm::mat4), glm::value_ptr(identity), sizeof(glm::mat4));
	UBOManager::getInstance().updateUBOData("Matrices", sizeof(glm::mat4) * 2, glm::value_ptr(identity), sizeof(glm::mat4));

	// Step 4: Bind UBO to Shader
	UBOManager::getInstance().bindUBOToShader("Matrices", shader->GetID(), "Matrices");

	//UBOManager::getInstance().createUBO("Transform", sizeof(vec[0]) * 9, 1);

	//UBOManager::getInstance().updateUBOData("Transform", 0, vec);
	// Step 4: Bind UBO to Shader
	//UBOManager::getInstance().bindUBOToShader("Transform", shader->GetID(), "Transform");


}

void Tree::Update(int index, float dt)
{
}

void Tree::Render(int index, Camera* camera)
{
	shader->Bind();

	Transform trans;
	trans.SetPos(glm::vec3(px[index], py[index], pz[index]));



	/*UBOManager::getInstance().updateUBOData("Matrices", 0, glm::value_ptr(trans.GetModel()), sizeof(glm::mat4));
	UBOManager::getInstance().updateUBOData("Matrices", sizeof(glm::mat4), glm::value_ptr(camera->GetView()), sizeof(glm::mat4));
	UBOManager::getInstance().updateUBOData("Matrices", sizeof(glm::mat4) * 2, glm::value_ptr(camera->GetProjection()), sizeof(glm::mat4));

	if (index == 0)
	{
		UBOManager::getInstance().updateUBOData("Transform", 0, testvec);
	}*/

	glm::mat4 model = trans.GetModel();

	UBOManager::getInstance().updateUBOData("Matrices", 0, glm::value_ptr(model), sizeof(glm::mat4));

	if (index == 0)
	{
		glm::mat4 view = camera->GetView();
		glm::mat4 projection = camera->GetProjection();
		
		UBOManager::getInstance().updateUBOData("Matrices", sizeof(glm::mat4), glm::value_ptr(view), sizeof(glm::mat4));
		UBOManager::getInstance().updateUBOData("Matrices", sizeof(glm::mat4) * 2, glm::value_ptr(projection), sizeof(glm::mat4));

	}

	texture1->Bind(texture1->getID());

	mesh->draw();

}