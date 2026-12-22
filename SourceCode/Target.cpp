#include "Target.h"
#include"../Engine/Model.h"
#include"TestScene.h"
#include"../Engine/EventBus.h"
#include"MoveComponent.h"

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
	hModel_ = Model::Load("balloon.fbx");
	assert(hModel_ >= 0);

	CollisionFilter filter = CollisionFilter(CollisionLayer::TARGET);
	SphereCollider* col = new SphereCollider(COL_OFFSET, COL_RADIUS, filter);
	AddCollider(col);

	move_ = new MoveComponent();
	move_->DisableGravity();
	move_->SetSpeed(MOVE_SPEED);
	move_->SetDirection(XMFLOAT3(0, 1, 0));

	SetDynamic();
}

void Target::Update()
{
	transform_.position_ = move_->Move(transform_);

	if (transform_.position_.y > HEIGHT_LIMIT)
	{
		Disable();
	}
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
	TestScene* testScene = dynamic_cast<TestScene*>(FindObject("TestScene"));
	if (testScene != nullptr)
	{
		EventBus* event = testScene->GetEvent();
		event->Publish<EventId::ADD_SCORE>(SCORE);

		//KillMe();
		Disable();
	}
}
