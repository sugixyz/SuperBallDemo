#pragma once
#include<vector>
#include<string>
#include<DirectXMath.h>

class TargetLoader
{
public:
	TargetLoader();
	~TargetLoader();

	std::vector<DirectX::XMFLOAT3> Load(std::string filename);
};