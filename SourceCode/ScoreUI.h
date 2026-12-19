#pragma once
#include"../Engine/UI.h"

class Text;
class EventBus;

class ScoreUI : public UI
{
public:
	ScoreUI(EventBus* event);
	~ScoreUI() override;

	void Initialize() override;
	void Draw() override;
	void Release() override;
private:
	void ChangeScore(int score);
private:
	EventBus* event_;
	int score_;
	int scoreEventId_;
	Text* text_;
};