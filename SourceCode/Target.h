#pragma once
#include "../Engine/GameObject.h"

class Target : public GameObject
{
public:
	Target(GameObject* parent);
	~Target() override;

	void Initialize() override;
	void Update() override;
	void Draw() override;
	void Release() override;

	void OnEnable() override;

	void OnCollision(const CollisionData& data) override;
private:
	int hModel_;
	MoveComponent* move_;
private:
	static constexpr float MOVE_SPEED = 1;
	static constexpr XMFLOAT3 COL_OFFSET = { 0.0f,0.0f,0.0f };
	static constexpr float COL_RADIUS = 0.2f;
	static constexpr int SCORE = 5;
	static constexpr float HEIGHT_LIMIT = 10.0f;
};