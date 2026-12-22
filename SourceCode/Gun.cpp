#include "Gun.h"
#include"../Engine/Model.h"
#include"Ball.h"

Gun::Gun(GameObject* parent)
	:GameObject(parent,"Gun"),
	hModel_(-1),
	ballPool_()
{
}

Gun::~Gun()
{
}

void Gun::Initialize()
{
	hModel_ = Model::Load("Gun.fbx");
	assert(hModel_ >= 0);
	SetDynamic();

	GameObject* parent = FindObject("TestScene");
	ballPool_.InitializePool<Ball>(parent, BALL_COUNT);
}

void Gun::Update()
{
}

void Gun::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Gun::Release()
{
}

void Gun::ShootBullet()
{
	Ball* ball = static_cast<Ball*>(ballPool_.AcquiredNext());
	if (ball == nullptr)return;

	//ボーンを取得
	XMFLOAT3 gunMuzzle = Model::GetBonePosition(hModel_, "muzzle");
	XMFLOAT3 gunBarrel = Model::GetBonePosition(hModel_, "barrel");
	XMVECTOR muzzle = XMLoadFloat3(&gunMuzzle);
	XMVECTOR barrel = XMLoadFloat3(&gunBarrel);
	XMVECTOR vMove = muzzle - barrel;
	
	//座標と移動方向を指定
	ball->SetPosition(gunMuzzle);

	XMFLOAT3 dir;
	XMStoreFloat3(&dir, XMVector3Normalize(vMove));
	ball->SetMoveDirection(dir);
}

void Gun::Reload()
{
	ballPool_.Reset();
}

void Gun::RefillBall(GameObject* obj)
{
	//無効化すればプールから取り出せるように
	obj->Disable();
}
