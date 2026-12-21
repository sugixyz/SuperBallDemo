#pragma once

class GameObject;

class ObjectSpawner
{
public:
	ObjectSpawner();
	~ObjectSpawner();

	bool SpawnObject(GameObject* parent);
};