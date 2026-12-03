#include "Target.h"
#include"../Engine/Model.h"

Target::Target(GameObject* parent)
	:GameObject(parent,"Target"),
	hModel_(-1),
	player_(nullptr)
{
}

Target::~Target()
{
}

void Target::Initialize()
{
	hModel_ = Model::Load("Target.fbx");
	assert(hModel_ >= 0);
}

void Target::Update()
{
	XMFLOAT3 playerPos = player_->GetWorldPosition();
	XMVECTOR pPos = XMLoadFloat3(&playerPos);

	XMFLOAT3 targetPos = this->GetWorldPosition();
	XMVECTOR tPos = XMLoadFloat3(&targetPos);

	XMVECTOR dist = pPos - tPos;
}

void Target::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);
}

void Target::Release()
{
}

void Target::OnEnable()
{
}

void Target::OnCollision(const CollisionData& data)
{
}

void Target::SetPlayer(GameObject* player)
{
	player_ = player;
}
