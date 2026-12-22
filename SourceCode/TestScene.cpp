#include"TestScene.h"
#include"Fighter.h"
#include"PlayerController.h"
#include"AutoController.h"
#include"ObjectSpawner.h"
#include"TargetSpawner.h"
#include"../Engine/SceneManager.h"

#include"../Engine/EventBus.h"
#include"../Engine/Canvas.h"
#include"TimerUI.h"
#include"ScoreUI.h"
#include"../Engine/Timer.h"
#include"../Engine/Input.h"

#include"DataHolder.h"

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene"),
	event_(nullptr),
	timer_(0.0f),
	prevTimer_(0.0f),
	score_(0),
	tagSpawner(nullptr)
{
}

//初期化
void TestScene::Initialize()
{
	Input::SetCursorLock(true);

	event_ = new EventBus();
	timer_ = PLAY_TIME + 1;
	prevTimer_ = timer_;

	InitializeUI();

	Fighter* fighter = Instantiate<Fighter>(this);
	fighter->SetController(new PlayerController());

	ObjectSpawner objSpawner = ObjectSpawner();
	objSpawner.SpawnObject(this);

	tagSpawner = new TargetSpawner();
	tagSpawner->Initialize(this);

	event_->Subscribe<EventId::ADD_SCORE>(
		[this](int value) 
		{
			this->AddScore(value);
		}
	);
}

//更新
void TestScene::Update()
{
	prevTimer_ = timer_;
	timer_ -= Timer::GetDeltaTime();

	if (timer_ <= 0.0f)
	{
		SceneManager* sceneManager = dynamic_cast<SceneManager*>(GetParent());
		sceneManager->ChangeScene(SCENE_ID_RESULT);

		DataHolder::score = score_;
	}
	else if (static_cast<int>(timer_) != static_cast<int>(prevTimer_))
	{
		event_->Publish<EventId::TIMER_UPDATED>(static_cast<int>(timer_));

		tagSpawner->SpawnTarget();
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

	ScoreUI* score = new ScoreUI(event_);
	Canvas::GetInstance().AddUI(score);
}

void TestScene::AddScore(int value)
{
	score_ += value;

	event_->Publish<EventId::SCORE_CHANGED>(score_);
}
