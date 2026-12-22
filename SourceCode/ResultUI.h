#pragma once
#include"../Engine/UI.h"

class Text;

class ResultUI : public UI
{
public:
	ResultUI();
	~ResultUI();

	void Initialize() override;
	void Draw() override;
	void Release() override;
private:
	Text* score_;
	Text* button_;
};