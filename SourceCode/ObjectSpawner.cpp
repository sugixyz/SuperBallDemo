#include "ObjectSpawner.h"
#include"ObjectLoader.h"
#include"Obstacle.h"
#include<string>

ObjectSpawner::ObjectSpawner()
{
}

ObjectSpawner::~ObjectSpawner()
{
}

bool ObjectSpawner::SpawnObject(GameObject* parent)
{
    const std::string filename = "objectData.csv";

    ObjectLoader loader = ObjectLoader();
    std::vector<ObjectData> spawnDatas = loader.Load(filename);

    for (auto data : spawnDatas)
    {
        if (data.name == "Obstacle")
        {
            Obstacle* obs = Instantiate<Obstacle>(parent);
            obs->SetObject(data);
        }
    }

    return true;
}
