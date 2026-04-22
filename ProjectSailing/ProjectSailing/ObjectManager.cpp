#include "ObjectManager.h"

ObjectManager& ObjectManager::GetInstance() {
	static ObjectManager instance;
	return instance;
}

void ObjectManager::RemoveObject(SOAGO* soago)
{

}

void ObjectManager::RemoveObject(GameObject* object)
{
	for (int i = 0; i < aosGameObjects.size(); i++)
	{
		if (aosGameObjects[i]->GetID() == object->GetID())
		{
			aosGameObjects[i]->Cleanup();
			delete aosGameObjects[i];
			aosGameObjects.erase(aosGameObjects.begin() + i);
		}
	}

	for (int i = 0; i < uiObjects.size(); i++)
	{
		if (uiObjects[i]->GetID() == object->GetID())
		{
			uiObjects[i]->Cleanup();
			delete uiObjects[i];
			uiObjects.erase(uiObjects.begin() + i);
		}
	}

	for (int i = 0; i < optionsObjects.size(); i++)
	{
		if (optionsObjects[i]->GetID() == object->GetID())
		{
			optionsObjects[i]->Cleanup();
			delete optionsObjects[i];
			optionsObjects.erase(optionsObjects.begin() + i);
		}
	}

}

GameObject* ObjectManager::FindObjectOfType(OBJECT_TYPE objectType)
{
	for (int i = 0; i < aosGameObjects.size(); i++)
	{
		if (aosGameObjects[i]->GetObjectType() == objectType)
		{
			return aosGameObjects[i];
		}
	}

	for (int i = 0; i < uiObjects.size(); i++)
	{
		if (uiObjects[i]->GetObjectType() == objectType)
		{
			return uiObjects[i];
		}
	}

	for (int i = 0; i < optionsObjects.size(); i++)
	{
		if (optionsObjects[i]->GetObjectType() == objectType)
		{
			return optionsObjects[i];
		}
	}

	std::cerr << "could not find object of type " << objectType << '\n';
}
