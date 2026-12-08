#include "ObjectSpawner.h"
#include"ObjectLoader.h"
#include"Obstacle.h"
#include"Target.h"
#include<string>

ObjectSpawner::ObjectSpawner()
    :parent_(nullptr)
{
}

ObjectSpawner::~ObjectSpawner()
{
}

bool ObjectSpawner::SpawnObject()
{
    const std::string filename = "objectData.csv";
    std::vector<ObjectData> spawnDatas = ObjectLoader::GetInstance().Load(filename);
    
    for (auto data : spawnDatas)
    {
        if (data.name == "Obstacle")
        {
            Obstacle* obs = Instantiate<Obstacle>(parent_);
            obs->SetObject(data);
        }
    }

    //Target* target = Instantiate<Target>(parent_);
    //target->SetPosition(0.0f, 2.0f, 2.0f);
    //target->SetRotateX(90);


    return true;
}
