#include "TitleUI.h"
#include"../Engine/Text.h"
#include"../Engine/Input.h"

TitleUI::TitleUI()
	:title_(nullptr),
	button_(nullptr)
{}

TitleUI::~TitleUI()
{}

void TitleUI::Initialize()
{
	title_ = new Text();
	title_->Initialize();

	button_ = new Text();
	button_->Initialize();
}

void TitleUI::Draw()
{
	title_->Draw(600,200,"PON!!");
	button_->Draw(500,500,"SPACE TO START");
}

void TitleUI::Release()
{}
