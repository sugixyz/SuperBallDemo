#include "TargetSpawner.h"
#include"Target.h"
#include"TargetLoader.h"
#include<cmath>

TargetSpawner::TargetSpawner()
    :targetPool_()
{
    posList_.clear();
}

TargetSpawner::~TargetSpawner()
{}

bool TargetSpawner::SpawnTarget()
{
    int size = posList_.size();
    int random = rand() % size;
    XMFLOAT3 pos = posList_[random];

    GameObject* target = targetPool_.Acquired();
    target->SetPosition(pos);

    return true;
}

void TargetSpawner::Initialize(GameObject* parent)
{
    targetPool_ = ObjectPool();
    targetPool_.InitializePool<Target>(parent, POOL_COUNT);


    const std::string filename = "targetData.csv";
    TargetLoader loader = TargetLoader();
    posList_ = loader.Load(filename);
}
