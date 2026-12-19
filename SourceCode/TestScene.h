#pragma once
#include "../Engine/GameObject.h"

class EventBus;

//テストシーンを管理するクラス
class TestScene : public GameObject
{
public:
	//コンストラクタ
	//引数：parent  親オブジェクト（SceneManager）
	TestScene(GameObject* parent);
	//初期化
	void Initialize() override;
	//更新
	void Update() override;
	//描画
	void Draw() override;
	//開放
	void Release() override;

	EventBus* GetEvent();
private:
	void InitializeUI();
	void AddScore(int value);
private:
	float prevTimer_;
	float timer_;
	EventBus* event_;
	int score_;
private:
	static constexpr float PLAY_TIME = 60.0f;
};