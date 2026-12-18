#include "TimerUI.h"
#include"../Engine/Text.h"
#include"../Engine/EventBus.h"

TimerUI::TimerUI(EventBus* event)
	:timer_(0.0f),
	text_(nullptr),
	event_(event),
	timerEventId_(0)
{
}

TimerUI::~TimerUI()
{
}

void TimerUI::Initialize()
{
	text_ = new Text();
	text_->Initialize();

	timerEventId_ = event_->Subscribe<EventId::TIMER_UPDATED>(
		[this](float timer)
		{
			UpdateTimer(timer);
		}
	);
}

void TimerUI::Draw()
{
	char timer[30];
	sprintf_s(timer, sizeof(timer), "TIME:%0.1f", timer_);
	text_->Draw(100, 100, timer);
}

void TimerUI::Release()
{
	event_->Unsubscribe<EventId::TIMER_UPDATED>(timerEventId_);

	text_->Release();
	delete text_;
}

void TimerUI::UpdateTimer(float timer)
{
	timer_ = timer;
}
 