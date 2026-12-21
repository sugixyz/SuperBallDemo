#include "TargetSpawner.h"
#include"Target.h"
#include"ObjectPool.h"
#include"TargetLoader.h"

TargetSpawner::TargetSpawner()
{}

TargetSpawner::~TargetSpawner()
{}

bool TargetSpawner::SpawnTarget(GameObject * parent, ObjectPool & pool)
{
    const std::string filename = "targetData.csv";

    TargetLoader loader = TargetLoader();
    std::vector<XMFLOAT3> spawnDatas = loader.Load(filename);

    pool.InitializePool<Target>(parent, 0);
    for (XMFLOAT3 data : spawnDatas)
    {
        Target* target = Instantiate<Target>(parent);
        target->SetPosition(data);
        pool.Register(target);
    }

    return false;
}
