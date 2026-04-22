#pragma once
#include "GameObject.h"

class Island : public GameObject
{
	using GameObject::GameObject;
public:
	void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, Texture* tex3, const char* filepath1, const char* filepath2, const char* filepath3);
	void Draw(Camera* camera) override;
	void Update(float dt) override;
	void Cleanup() override;
	void SetSunPos(glm::vec3 sp) { sunPos = sp; };
	float GetTerrainHeightAt(int x, int y) { return heights[x][y]; }
	bool IsOnIsland(glm::vec3 pos);
	glm::vec3 GetNormalAt(int x, int y) { return normals[x][y]; };

private:
	void LoadTerrain(Mesh* msh, Texture* tex1, Texture* tex2, Texture* tex3, const char* filepath1, const char* filepath2, const char* filepath3);


	Texture* texture1 = nullptr, * texture2 = nullptr, * texture3 = nullptr;
	Shader* shader = nullptr;
	Mesh* mesh = nullptr;

	float heights[101][101] = {};
	glm::vec3 normals[100][100] = {};
	float maxHeight = 0;
	float minHeight = 9999;
	glm::vec3 sunPos;

};

