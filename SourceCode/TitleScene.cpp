#include "TitleScene.h"
#include"../Engine/Input.h"
#include"../Engine/SceneManager.h"
#include"../Engine/Canvas.h"
#include"TitleUI.h"

TitleScene::TitleScene(GameObject* parent)
	:GameObject(parent,"TitleScene")
{}

void TitleScene::Initialize()
{
	Input::SetCursorLock(false);

	TitleUI* title = new TitleUI();
	Canvas::GetInstance().AddUI(title);
}

void TitleScene::Update()
{
	if (Input::IsKeyDown(DIK_SPACE))
	{
		SceneManager* sceneManager = dynamic_cast<SceneManager*>(GetParent());
		sceneManager->ChangeScene(SCENE_ID_TEST);
	}
}

void TitleScene::Draw()
{}

void TitleScene::Release()
{}
