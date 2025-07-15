#pragma once
#include "Player.h"

class Game
{
public:
	Game();
	void Update();
	void Draw();
	void Shutdown();

private:
	float delta_time;
	float fixed_delta_time;
	Player m_player;
};
