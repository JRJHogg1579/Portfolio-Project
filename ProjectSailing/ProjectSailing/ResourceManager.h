#pragma once
#include <vector>
#include "Mesh.h"
#include "Texture.h"
#include "Shader.h"


class ResourceManager
{
public:
	static ResourceManager& GetInstance(); // Singleton instance 

	void LoadMesh(const std::string& filename, MESH_TAG tag);

	void LoadTexture(const std::string& filename, TEXTURE_TAG tag);

	void LoadShader(const std::string& vertFile, const std::string& fragFile, SHADER_TAG tag);
	void LoadShader(const std::string& vertFile, const std::string& geoFile, const std::string& fragFile, SHADER_TAG tag);

	Mesh* GetMesh(MESH_TAG tag);
	Texture* GetTexture(TEXTURE_TAG tag);
	Shader* GetShader(SHADER_TAG tag);


private:
	ResourceManager() = default;
	~ResourceManager() = default;

	ResourceManager(const ResourceManager&) = delete;
	ResourceManager& operator=(const ResourceManager&) = delete;



	// Manager to store meshes, shaders, textures and audio
	std::vector<Mesh*> meshList;
	std::vector<Texture*> textureList;
	std::vector<Shader*> shaderList;

	// Add audio


};

