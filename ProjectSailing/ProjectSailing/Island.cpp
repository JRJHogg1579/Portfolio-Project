#include "Island.h"
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include "stb_image.h"

void Island::Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, Texture* tex3, const char* filepath1, const char* filepath2, const char* filepath3)
{
	transform = trans;
	shader = sha;
	LoadTerrain(msh, tex1, tex2, tex3, filepath1, filepath2, filepath3);
}

void Island::Draw(Camera* camera)
{
	shader->Bind();
	shader->Update(*transform, *camera);
	shader->setMat4("modelMatrix", transform->GetModel());
	shader->setFloat("maxHeight", maxHeight);
	shader->setVec3("sunPos", sunPos);

	GLuint t1L = glGetUniformLocation(shader->GetID(), "grassTexture"); //texture 1 location

	glActiveTexture(GL_TEXTURE0); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, texture1->getID());
	glUniform1i(t1L, 0);

	GLuint t2L = glGetUniformLocation(shader->GetID(), "rockTexture"); //texture 2 location

	glActiveTexture(GL_TEXTURE1); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, texture2->getID());
	glUniform1i(t2L, 1);

	GLuint t3L = glGetUniformLocation(shader->GetID(), "sandTexture"); //texture 3 location

	glActiveTexture(GL_TEXTURE2); //set acitve texture unit
	glBindTexture(GL_TEXTURE_2D, texture3->getID());
	glUniform1i(t3L, 2);

	mesh->draw();
}

void Island::Update(float dt)
{

}

void Island::Cleanup()
{

}

void Island::LoadTerrain(Mesh* msh, Texture* tex1, Texture* tex2, Texture* tex3, const char* filepath1, const char* filepath2, const char* filepath3)
{
	// Load in the terrain mesh
	mesh = msh;

	// Read in the max height
	std::ifstream inputFile(filepath1);
	std::string str;
	while (std::getline(inputFile, str))
	{
		maxHeight = std::stof(str);
	}
	inputFile.close();

	// Load in the heightmap
	int width, height, numComponents;
	width = 101;
	height = 101;
	numComponents = 101 * 101;
	unsigned char* imageData = stbi_load(filepath2, &width, &height, &numComponents, 4);

	if (imageData == NULL)
	{
		std::cerr << "texture load failed" << filepath2 << std::endl;
	}

	int n = 0;
	for (int i = 0; i < width; i++)
	{
		for (int j = 0; j < height; j++)
		{
			float height = imageData[n];// / 255 * maxHeight;

			heights[i][j] = (float)((height / 255.0f) * maxHeight);
			n += 4;
		}
	}

	delete[] imageData;

	// Load the terrain normals
	imageData = stbi_load(filepath3, &width, &height, &numComponents, 4);

	if (imageData == NULL)
	{
		std::cerr << "texture load failed" << filepath3 << std::endl;
	}

	n = 0;
	for (int i = 0; i < width; i++)
	{
		for (int j = 0; j < height; j++)
		{
			float r = imageData[n];
			float g = imageData[n + 1];
			float b = imageData[n + 2];


			normals[i][j].x = (float)((r / 255) * 2) - 1;
			normals[i][j].y = (float)((g / 255) * 2) - 1;
			normals[i][j].z = (float)((b / 255) * 2) - 1;
			n += 4;

		}
	}

	delete[] imageData;

	texture1 = tex1;
	texture1->Bind(texture1->getID());


	texture2 = tex2;
	texture2->Bind(texture2->getID());

	texture3 = tex3;
	texture3->Bind(texture3->getID());
}

bool Island::IsOnIsland(glm::vec3 pos)
{
	glm::vec3 iPos = *transform->GetPos();

	if (pos.x > iPos.x && pos.z > iPos.z && pos.x < iPos.x + 100 && pos.z < iPos.z + 100)
	{
		return true;
	}
	else
	{
		return false;
	}
}