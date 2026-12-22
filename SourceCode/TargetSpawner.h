#pragma once
#include<vector>
#include<DirectXMath.h>
#include"ObjectPool.h"

class GameObject;

class TargetSpawner
{
public:
	TargetSpawner();
	~TargetSpawner();

	bool SpawnTarget();
	void Initialize(GameObject* parent);
private:
	ObjectPool targetPool_;
	std::vector<DirectX::XMFLOAT3> posList_;
private:
	static constexpr int POOL_COUNT = 30;
};