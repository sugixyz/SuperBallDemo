#pragma once

class GameObject;
class ObjectPool;

class TargetSpawner
{
public:
	TargetSpawner();
	~TargetSpawner();

	bool SpawnTarget(GameObject* parent,ObjectPool& pool);
};