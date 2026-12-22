#include "ResultUI.h"
#include"../Engine/Text.h"
#include"DataHolder.h"

ResultUI::ResultUI()
	:score_(nullptr),
	button_(nullptr)
{}

ResultUI::~ResultUI()
{}

void ResultUI::Initialize()
{
	score_ = new Text();
	score_->Initialize();

	button_ = new Text();
	button_->Initialize();
}

void ResultUI::Draw()
{
	int score = DataHolder::score;
	char scoreText[20];
	sprintf_s(scoreText, sizeof(scoreText), "SCORE : %3d", score);
	score_->Draw(500, 200, scoreText);
	button_->Draw(500, 500, "SPACE TO TITLE");
}

void ResultUI::Release()
{}
