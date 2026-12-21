#pragma once
#include "../Engine/GameObject.h"
#include"ObjectPool.h"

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
	//タイマー
	float prevTimer_;
	float timer_;
	//スコア
	int score_;
	//イベントバスのポインタ
	EventBus* event_;
	//的のオブジェクトプール
	ObjectPool targetPool_;
private:
	static constexpr float PLAY_TIME = 60.0f;
};