#pragma once
#include "Player.h"
#include "Physics.h"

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
	Body m_body1;
	Body m_body2;
	Camera2D camera;
	const int screen_width;
	const int screen_height;
};
