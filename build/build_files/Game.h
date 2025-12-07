#pragma once
#include "Player.h"
#include "Physics.h"
#include <vector>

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
	Camera2D camera;
	std::vector<Body> dy_bodies;
	std::vector<Body> static_bodies;
};
