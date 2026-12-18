#pragma once
#include"../Engine/UI.h"

class Text;
class EventBus;

class TimerUI : public UI
{
public:
	TimerUI(EventBus* event);
	~TimerUI() override;

	void Initialize() override;
	void Draw() override;
	void Release() override;
private:
	void UpdateTimer(float timer);
private:
	EventBus* event_;
	float timer_;
	int timerEventId_;
	Text* text_;
};