#include"TestScene.h"
#include"Fighter.h"
#include"PlayerController.h"
#include"AutoController.h"
#include"ObjectSpawner.h"

//コンストラクタ
TestScene::TestScene(GameObject * parent)
	: GameObject(parent, "TestScene"),
	score_(nullptr)
{
}

//初期化
void TestScene::Initialize()
{
	score_ = new Score();

	Fighter* fighter = Instantiate<Fighter>(this);
	fighter->SetController(new PlayerController());

	ObjectSpawner spawner = ObjectSpawner();
	spawner.SetObjectParent(this);
	spawner.SpawnObject();

	//Fighter* ai = Instantiate<Fighter>(this);
	//ai->SetController(new AutoController());

}

//更新
void TestScene::Update()
{
}

//描画
void TestScene::Draw()
{
}

//開放
void TestScene::Release()
{
}
