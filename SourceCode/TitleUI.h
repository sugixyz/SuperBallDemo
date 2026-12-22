#pragma once
#include"../Engine/UI.h"

class Text;

class TitleUI : public UI
{
public:
	TitleUI();
	~TitleUI();

	void Initialize() override;
	void Draw() override;
	void Release() override;
private:
	Text* title_;
	Text* button_;
};