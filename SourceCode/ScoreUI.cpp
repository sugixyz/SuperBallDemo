#include "ScoreUI.h"
#include"../Engine/Text.h"
#include"../Engine/EventBus.h"

ScoreUI::ScoreUI(EventBus* event)
	:score_(0.0f),
	text_(nullptr),
	event_(event),
	scoreEventId_(0)
{}

ScoreUI::~ScoreUI()
{}

void ScoreUI::Initialize()
{
	text_ = new Text();
	text_->Initialize();

	scoreEventId_ = event_->Subscribe<EventId::SCORE_CHANGED>(
		[this](int score)
		{
			ChangeScore(score);
		}
	);
}

void ScoreUI::Draw()
{
	char timer[30];
	sprintf_s(timer, sizeof(timer), "SCORE:%d", score_);
	text_->Draw(20, 90, timer);
}

void ScoreUI::Release()
{
	event_->Unsubscribe<EventId::SCORE_CHANGED>(scoreEventId_);

	text_->Release();
	delete text_;
}

void ScoreUI::ChangeScore(int score)
{
	score_ = score;
}
