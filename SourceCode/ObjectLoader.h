#pragma once
#include<vector>
#include"ObjectData.h"
class ObjectLoader
{
public:
	ObjectLoader();
	~ObjectLoader();

	std::vector<ObjectData> Load(std::string filename);
};