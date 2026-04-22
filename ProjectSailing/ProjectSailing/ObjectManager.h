#pragma once
#include "GameObject.h"
#include "Skybox.h"

class ObjectManager
{
	// Container class to hold soa and aos objects for the update and 
	// render managers to avoid duplication of data
public:
	static ObjectManager& GetInstance(); // Singleton instance 
	
	std::vector<SOAGO*> soaGameObjects;
	std::vector<GameObject*> aosGameObjects;
	std::vector<GameObject*> uiObjects;
	std::vector<GameObject*> equipmentObjects;
	std::vector<GameObject*> optionsObjects;

	Skybox* skybox = nullptr;

	void RemoveObject(SOAGO* soago);
	void RemoveObject(GameObject* object);
	Skybox* GetSkybox() { return skybox; };
	GameObject* FindObjectOfType(OBJECT_TYPE objectType);

	int GetID() { int i = IDCap; IDCap++; return i; };


private:
	ObjectManager() = default;
	~ObjectManager() = default;

	ObjectManager(const ObjectManager&) = delete;
	ObjectManager& operator=(const ObjectManager&) = delete;

	int IDCap = 0;
};

