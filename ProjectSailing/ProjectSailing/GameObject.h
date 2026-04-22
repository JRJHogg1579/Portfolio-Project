#pragma once
#include "Transform.h"
#include "Mesh.h"
#include "Shader.h"
#include "Texture.h"

enum OBJECT_TYPE
{
	NULLTYPE,
	TREE,
	BACKGROUND,
	WATER,

	OPTIONS_TITLE,

	OPTIONS_RETURN,
	OPTIONS_CONTROLS,
	OPTIONS_SQUIT,
	OPTIONS_QUIT,

	OPTIONS_CTRL_TITLE,
	OPTIONS_CTRL1,
	OPTIONS_CTRL2,
	OPTIONS_CTRL3,
	OPTIONS_CTRL4,
	OPTIONS_CTRL5,
	OPTIONS_CTRL_RETURN

};


struct SOAGO
{

public:
	SOAGO(float upFr) : updateFreq(upFr) {}

	// Getters and setters
	void Push(Transform trans, int id)
	{
		IDs.push_back(id);

		// Transform
		px.push_back(trans.GetPos()->x);
		py.push_back(trans.GetPos()->y);
		pz.push_back(trans.GetPos()->z);

		// Scale
		sx.push_back(trans.GetScale()->x);
		sy.push_back(trans.GetScale()->y);
		sz.push_back(trans.GetScale()->z);

		// Rotation
		rx.push_back(trans.GetRot()->x);
		ry.push_back(trans.GetRot()->y);
		rz.push_back(trans.GetRot()->z);

		updateEnabled.push_back(true);
		renderEnabled.push_back(true);

		testvec.push_back(px.back());
		testvec.push_back(py.back());
		testvec.push_back(pz.back());
		testvec.push_back(rx.back());
		testvec.push_back(ry.back());
		testvec.push_back(rz.back());
		testvec.push_back(sx.back());
		testvec.push_back(sy.back());
		testvec.push_back(sz.back());

		size++;
	}

	int GetSize() { return size; }

	void SetPosition(glm::vec3 pos, int index)
	{
		// Update position
		px[index] = pos.x;
		py[index] = pos.y;
		pz[index] = pos.z;
	}

	glm::vec3 GetPosition(int index)
	{
		// Get position
		glm::vec3 pos;
		pos.x = px[index];
		pos.y = py[index];
		pos.z = pz[index];

		return pos;
	}

	void SetScale(glm::vec3 scale, int index)
	{
		// Update scale
		sx[index] = scale.x;
		sy[index] = scale.y;
		sz[index] = scale.z;
	}

	glm::vec3 GetScale(int index)
	{
		// Get scale
		glm::vec3 scale;
		scale.x = sx[index];
		scale.y = sy[index];
		scale.z = sz[index];

		return scale;
	}

	void SetRotation(glm::vec3 rot, int index)
	{
		// Update position
		rx[index] = rot.x;
		ry[index] = rot.y;
		rz[index] = rot.z;
	}

	glm::vec3 GetRotation(int index)
	{
		// Get position
		glm::vec3 rot;
		rot.x = rx[index];
		rot.y = ry[index];
		rot.z = rz[index];

		return rot;
	}

	bool GetUpdateEnabled(int index) { return updateEnabled[index]; }
	bool GetRenderEnabled(int index) { return renderEnabled[index]; }

	void SetUpdateEnabled(int index, bool state) { updateEnabled[index] = state; }
	void SetRenderEnabled(int index, bool state) { renderEnabled[index] = state; }

	virtual void Render(int index, Camera* cam) {}
	virtual void Update(int index, float dt) {}

	int GetID(int index) { return IDs[index]; }

	bool CanUpdate(float dt)
	{
		timeSinceUpdate += dt;

		bool canUpdate = false;

		if (timeSinceUpdate >= updateFreq)
		{
			// If enough time has passed then return true and reset the time since
			// last update
			canUpdate = true;
			timeSinceUpdate = (timeSinceUpdate - updateFreq);
		}
		else
		{
			// Otherwise return false
			canUpdate = false;
		}

		return canUpdate;
	}

protected:
	// Transform position
	std::vector<float> px;
	std::vector<float> py;
	std::vector<float> pz;

	// Transform scale
	std::vector<float> sx;
	std::vector<float> sy;
	std::vector<float> sz;

	// Rotation
	std::vector<float> rx;
	std::vector<float> ry;
	std::vector<float> rz;

	// Update and render enabled/disabled
	std::vector<bool> updateEnabled;
	std::vector<bool> renderEnabled;

	// Tags
	OBJECT_TYPE objectType = NULLTYPE;
	Mesh* mesh;

	// Update frequency settings
	float updateFreq = 0.0f;
	float timeSinceUpdate = 0.0f;

	int size = 0;

	std::vector<float> testvec;

	std::vector<int> IDs;
};

class GameObject
{
public:
	GameObject(int id) : ID(id) {};

	virtual void Initialise() {};
	virtual void Initialise(Transform* trans) { transform = trans; };
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, Texture* tex3) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex, unsigned int skyboxid) {};
	virtual void Initialise(Transform* trans, Mesh* msh1, Mesh* msh2, Shader* sha1, Shader* sha2, Texture* tex, unsigned int skyboxid, glm::vec3 vec) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex, unsigned int skyboxid, glm::vec3 vec) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, Camera* cam) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, unsigned int skyboxid) {};
	virtual void Initialise(Transform* trans, Mesh* msh1, Mesh* msh2, Shader* sha1, Shader* sha2, Texture* tex, Texture* ftex1, Texture* ftex2, Texture* ftex3, unsigned int skyboxid, glm::vec3 vec) {};
	virtual void Initialise(Transform* trans, Mesh* msh, Shader* sha, Texture* tex1, Texture* tex2, Texture* tex3, unsigned int skyboxid) {};
	
	virtual void Update(float dt) {}
	virtual void Draw(Camera* camera) {};
	virtual void Cleanup() {};

	// Getters
	glm::vec3* GetPosition() { return transform->GetPos(); };
	glm::vec3* GetRotation() { return transform->GetRot(); };
	glm::vec3* GetScale() { return transform->GetScale(); };
	bool GetRenderEnabled() { return renderEnabled; }
	bool GetUpdateEnabled() { return updateEnabled; }
	int GetID() { return ID; };
	OBJECT_TYPE GetObjectType() { return objectType; };
	void SetObjectType(OBJECT_TYPE type) { objectType = type; }

	// Setters
	void SetPosition(glm::vec3 pos) { transform->SetPos(pos); };
	void SetPosition(float x, float y, float z) { transform->SetPos(glm::vec3(x, y, z)); };
	void SetRotation(glm::vec3 rot) { transform->SetRot(rot); };
	void SetRotation(float x, float y, float z) { transform->SetRot(glm::vec3(x, y, z)); };
	void SetScale(glm::vec3 scale) { transform->SetScale(scale); };
	void SetScale(float x, float y, float z) { transform->SetScale(glm::vec3(x, y, z)); };
	void SetRenderEnabled(bool state) { renderEnabled = state; }
	void SetUpdateEnabled(bool state) { updateEnabled = state; }

protected:
	Transform* transform = nullptr;
	Mesh* mesh = nullptr;

	bool renderEnabled = true;
	bool updateEnabled = true;

	OBJECT_TYPE objectType = NULLTYPE;
	int ID = -1;
};