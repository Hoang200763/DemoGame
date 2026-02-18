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
	World world;
	float delta_time;
	float fixed_delta_time;
};
