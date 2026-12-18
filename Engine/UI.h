#pragma once

class UI
{
public:
	virtual ~UI() = default;

	virtual void Initialize() = 0;
	virtual void Draw() = 0;
	virtual void Release() = 0;
};