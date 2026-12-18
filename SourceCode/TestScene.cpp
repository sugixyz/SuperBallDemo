#include"TestScene.h"
#include"Fighter.h"
#include"PlayerController.h"
#include"AutoController.h"
#include"ObjectSpawner.h"
#include"../Engine/SceneManager.h"

#include"../Engine/EventBus.h"
#include"../Engine/Canvas.h"
#include"TimerUI.h"
#include"../Engine/Timer.h"

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene"),
	event_(nullptr)
{
}

//初期化
void TestScene::Initialize()
{
	event_ = new EventBus();

	InitializeUI();

	Fighter* fighter = Instantiate<Fighter>(this);
	fighter->SetController(new PlayerController());

	ObjectSpawner spawner = ObjectSpawner();
	spawner.SetObjectParent(this);
	spawner.SpawnObject();
}

//更新
void TestScene::Update()
{
	static int second = 0;
	static float timer = 0.0f;
	timer += Timer::GetDeltaTime();

	if (timer >= 1.0f)
	{
		second++;
		event_->Publish<EventId::TIMER_UPDATED>(second);
		timer = 0.0f;
	}
}

//描画
void TestScene::Draw()
{
}

//開放
void TestScene::Release()
{
	event_->ClearAll();
	delete event_;
}

EventBus* TestScene::GetEvent()
{
	return event_;
}

void TestScene::InitializeUI()
{
	TimerUI* timer = new TimerUI(event_);
	Canvas::GetInstance().AddUI(timer);
}
