#pragma once
#include <glm\glm.hpp>
#include <GL\glew.h>
#include <string>
#include "obj_loader.h"

struct Vertex
{
public:
	Vertex(const glm::vec3& pos, const glm::vec2& texCoord)
	{
		this->pos = pos;
		this->texCoord = texCoord;
		this->normal = normal;
	}

	glm::vec3* GetPos() { return &pos; }
	glm::vec2* GetTexCoord() { return &texCoord; }
	glm::vec3* GetNormal() { return &normal; }

private:
	glm::vec3 pos;
	glm::vec2 texCoord;
	glm::vec3 normal;
};

struct Sphere
{
public:

	Sphere() {}

	Sphere(glm::vec3& pos, float radius)
	{
		this->pos = pos;
	}

	glm::vec3 GetPos() { return pos; }
	float GetRadius() { return radius; }

	void SetPos(glm::vec3 pos)
	{
		this->pos = pos;
	}

	void SetRadius(float radius)
	{
		this->radius = radius;
	}

private:
	glm::vec3 pos;
	float radius;
};

enum MESH_TAG
{
	TREE_MESH,
	SQUARE_MESH,
	FISHING_ROD_MESH,
	BALL_MESH,
	BOAT_MESH,
	WATER_MESH,
	MAST_MESH,
	CENTRE_SQUARE_MESH,
	ISLAND_MESH1,
	FISH_MESH,
	NULL_MESH_TAG
};

class Mesh
{
public:

	Mesh(MESH_TAG tag);
	~Mesh();


	void draw();
	void loadModel(const std::string& filename);
	glm::vec3 getSpherePos() { return meshSphere.GetPos(); }
	float getSphereRadius() { return meshSphere.GetRadius(); }
	void UpdateTexBuffer(std::vector<glm::vec2> vec);
	MESH_TAG GetTag() { return meshTag; }

	void initModel(const IndexedModel& model);
	void updateSphereData(glm::vec3 pos, float radius);
	void init(Vertex* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices);


private:


	enum
	{
		POSITION_VERTEXBUFFER,
		TEXCOORD_VB,
		NORMAL_VB,
		INDEX_VB,
		TEXTUV,
		NUM_BUFFERS
	};

	Sphere meshSphere;
	GLuint vertexArrayObject;
	GLuint vertexArrayBuffers[NUM_BUFFERS]; // create our array of buffers
	unsigned int drawCount; //how much of the vertexArrayObject do we want to draw
	MESH_TAG meshTag = NULL_MESH_TAG;
};