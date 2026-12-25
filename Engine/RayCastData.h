#pragma once
#include<DirectXMath.h>

//レイキャスト用構造体
struct RayCastData
{
	DirectX::XMFLOAT3	start;	//レイ発射位置
	DirectX::XMFLOAT3	dir;	//レイの向きベクトル
	float       dist;	//衝突点までの距離
	bool        isHit;	//レイが当たったか
	DirectX::XMFLOAT3 normal;	//法線

	RayCastData()
		:start({0.0f, 0.0f, 0.0f}),
		dir({0.0f,0.0f,0.0f}),
		dist(99999.0f),
		isHit(false),
		normal({0.0f,0.0f,0.0f})
	{}
};