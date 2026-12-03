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

	void SetPlayer(GameObject* player);
private:
	int hModel_;
	GameObject* player_;
};