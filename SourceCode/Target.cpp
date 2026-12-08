#include "Target.h"
#include"../Engine/Model.h"

Target::Target(GameObject* parent)
	:GameObject(parent,"Target"),
	hModel_(-1)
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
}

void Target::Draw()
{
	Model::SetTransform(hModel_, transform_);
	Model::Draw(hModel_);


	Transform transform = transform_;
	transform.rotate_.x = transform_.rotate_.x * -1.0f;
	transform.rotate_.y = transform_.rotate_.y * -1.0f;
	transform.rotate_.z = transform_.rotate_.z * -1.0f;
	Model::SetTransform(hModel_, transform);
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
