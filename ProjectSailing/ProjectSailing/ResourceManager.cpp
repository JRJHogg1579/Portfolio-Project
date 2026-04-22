#include "ResourceManager.h"

ResourceManager& ResourceManager::GetInstance() {
	static ResourceManager instance;
	return instance;
}

void ResourceManager::LoadMesh(const std::string& filename, MESH_TAG tag)
{

	bool loaded = false;
	// Check if the mesh is alreday loaded
	for (int i = 0; i < meshList.size(); i++)
	{
		if (meshList[i]->GetTag() == tag)
		{
			loaded = true;
		}
	}
	
	if (!loaded)
	{
		Mesh* newMesh = new Mesh(tag);
		newMesh->loadModel(filename);
		meshList.push_back(newMesh);
	}
}

void ResourceManager::LoadTexture(const std::string& filename,  TEXTURE_TAG tag)
{
	bool loaded = false;
	// Check if the texture is alreday loaded
	for (int i = 0; i < textureList.size(); i++)
	{
		if (textureList[i]->GetTag() == tag)
		{
			loaded = true;
		}
	}

	if (!loaded)
	{
		Texture* newTex = new Texture(tag);
		newTex->load(filename);
		textureList.push_back(newTex);
	}
}

void ResourceManager::LoadShader(const std::string& vertFile, const std::string& fragFile, SHADER_TAG tag)
{
	bool loaded = false;

	// Check if the shader is alreday loaded
	for (int i = 0; i < shaderList.size(); i++)
	{
		if (shaderList[i]->GetTag() == tag)
		{
			loaded = true;
		}
	}

	if (!loaded)
	{
		Shader* newShader = new Shader(tag);
		newShader->Init(vertFile, fragFile);
		shaderList.push_back(newShader);
	}
}

void ResourceManager::LoadShader(const std::string& vertFile, const std::string& geoFile, const std::string& fragFile, SHADER_TAG tag)
{
	bool loaded = false;

	// Check if the shader is alreday loaded
	for (int i = 0; i < shaderList.size(); i++)
	{
		if (shaderList[i]->GetTag() == tag)
		{
			loaded = true;
		}
	}

	if (!loaded)
	{
		Shader* newShader = new Shader(tag);
		newShader->Init(vertFile, geoFile, fragFile);
		shaderList.push_back(newShader);
	}
}

Mesh* ResourceManager::GetMesh(MESH_TAG tag)
{
	Mesh* mesh = nullptr;

	for (int i = 0; i < meshList.size(); i++)
	{
		if (meshList[i]->GetTag() == tag)
		{
			mesh = meshList[i];
			break;
		}
	}

	if (mesh == nullptr)
	{
		std::cerr << "Mesh with tag " << tag << " cannot be found" << '\n';
	}
	
	return mesh;
}

Texture* ResourceManager::GetTexture(TEXTURE_TAG tag)
{
	Texture* texture = nullptr;

	for (int i = 0; i < textureList.size(); i++)
	{
		if (textureList[i]->GetTag() == tag)
		{
			texture = textureList[i];
			break;
		}
	}

	if (texture == nullptr)
	{
		std::cerr << "Texture with tag " << tag << " cannot be found" << '\n';
	}

	return texture;
}

Shader* ResourceManager::GetShader(SHADER_TAG tag)
{
	Shader* shader = nullptr;

	for (int i = 0; i < shaderList.size(); i++)
	{
		if (shaderList[i]->GetTag() == tag)
		{
			shader = shaderList[i];
			break;
		}
	}

	if (shader == nullptr)
	{
		std::cerr << "Shader with tag " << tag << " cannot be found" << '\n';
	}

	return shader;
}