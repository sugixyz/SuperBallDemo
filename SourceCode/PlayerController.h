#pragma once
#include"Controller.h"

class PlayerController : public Controller
{
public:
	PlayerController();
	~PlayerController() override;

	void Update() override;
private:
	void MoveInput();
	void RotateInput();
	void CameraInput();
	void ShootInput();
	void JumpInput();
private:
	//マウス感度
	static constexpr float MOUSE_SENSITIVITY = 0.3f;
	//マウスの閾値
	static constexpr float MOUSE_THRESHOLD = 0.1f;
};