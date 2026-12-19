#include "PlayerController.h"
#include"../Engine/Input.h"
#include"../Engine/Timer.h"
#include<cmath>

PlayerController::PlayerController()
{
	fighterInput_ = FighterInput();
}

PlayerController::~PlayerController()
{
}

void PlayerController::Update()
{
	fighterInput_.Initialize();

	fighterInput_.isCameraOwner = true;
	MoveInput();
	RotateInput();
	CameraInput();
	ShootInput();
	JumpInput();
}

void PlayerController::MoveInput()
{
	if (Input::IsKey(DIK_W))fighterInput_.moveInput.y = 1.0f;
	else if (Input::IsKey(DIK_S))fighterInput_.moveInput.y = -1.0f;

	if (Input::IsKey(DIK_A))fighterInput_.moveInput.x = -1.0f;
	else if (Input::IsKey(DIK_D))fighterInput_.moveInput.x = 1.0f;
}

void PlayerController::RotateInput()
{
	if (Input::IsKey(DIK_LEFT))
	{
		fighterInput_.rotateInput.x = -1.0f;
		return;
	}
	else if (Input::IsKey(DIK_RIGHT))
	{
		fighterInput_.rotateInput.x = 1.0f;
		return;
	}

	XMFLOAT3 mouseMove = Input::GetMouseMove();
	XMFLOAT2 mouseDelta = XMFLOAT2(mouseMove.x, mouseMove.y);
	if (std::abs(mouseDelta.x * MOUSE_SENSITIVITY) >= MOUSE_THRESHOLD)
	{
		fighterInput_.rotateInput.x = mouseDelta.x * MOUSE_SENSITIVITY;
	}
}

void PlayerController::CameraInput()
{
	if (Input::IsKey(DIK_UP))
	{
		fighterInput_.cameraInput.y = 1.0f;
		return;
	}
	else if (Input::IsKey(DIK_DOWN))
	{
		fighterInput_.cameraInput.y = -1.0f;
		return;
	}

	XMFLOAT3 mouseMove = Input::GetMouseMove();
	XMFLOAT2 mouseDelta = XMFLOAT2(mouseMove.x, mouseMove.y);
	if (std::abs(mouseDelta.y * MOUSE_SENSITIVITY) >= MOUSE_THRESHOLD)
	{
		fighterInput_.cameraInput.y = mouseDelta.y * MOUSE_SENSITIVITY;
	}
}

void PlayerController::ShootInput()
{
	static float timer = 0.0f;
	
	bool isShootPress = false;
	bool isShootPressed = false;
	if (Input::IsKeyDown(DIK_RETURN) || Input::IsMouseButtonDown(Input::MouseButton::LEFT))
	{
		isShootPress = true;
	}
	else if (Input::IsKey(DIK_RETURN) || Input::IsMouseButton(Input::MouseButton::LEFT))
	{
		isShootPressed = true;
	}

	if (isShootPress)fighterInput_.isShootPressed = true;
	else if (isShootPressed)
	{
		timer += Timer::GetDeltaTime();
		if (timer >= 0.2f)
		{
			fighterInput_.isShootPressed = true;
			timer = 0.0f;
		}
	}
	else
	{
		timer = 0.0f;
	}
}

void PlayerController::JumpInput()
{
	if (Input::IsKeyDown(DIK_SPACE))fighterInput_.isJumpPressed = true;
}