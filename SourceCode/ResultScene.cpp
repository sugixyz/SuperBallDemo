#include "ResultScene.h"
#include"../Engine/Input.h"
#include"../Engine/SceneManager.h"
#include"../Engine/Canvas.h"
#include"ResultUI.h"

ResultScene::ResultScene(GameObject* parent)
	:GameObject(parent, "ResultScene")
{}

void ResultScene::Initialize()
{
	Input::SetCursorLock(false);

	ResultUI* result = new ResultUI();
	Canvas::GetInstance().AddUI(result);
}

void ResultScene::Update()
{
	if (Input::IsKeyDown(DIK_SPACE))
	{
		SceneManager* sceneManager = dynamic_cast<SceneManager*>(GetParent());
		sceneManager->ChangeScene(SCENE_ID_TITLE);
	}
}

void ResultScene::Draw()
{}

void ResultScene::Release()
{}
