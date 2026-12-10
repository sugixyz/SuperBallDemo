#pragma once

class Score
{
public:
	Score();
	~Score();

	void AddScore(int amount);
	int GetScore();
private:
	int score_;
};