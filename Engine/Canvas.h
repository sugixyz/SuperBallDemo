#pragma once
#include<vector>

class UI;

class Canvas
{
public:
	static Canvas& GetInstance()
	{
		static Canvas instance;
		return instance;
	}

	//コピーの禁止
	Canvas(const Canvas&) = delete;
	Canvas& operator= (const Canvas&) = delete;

	void ClearCanvas();

	//UIの描画
	void DrawUI();

	void AddUI(UI* ui);
private:
	Canvas();
	~Canvas();
private:
	std::vector<UI*> uiList_;
};