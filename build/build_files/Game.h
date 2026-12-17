#pragma once
#include "Player.h"
#include "Physics.h"
#include "raylib.h"
#include <vector>
#include <array>
#include "tileson.h"
#include "Tilemap.h"


class Game
{
public:
	Game();
	void Update();
	void Draw();
	void Shutdown();

private:
	World world;
	Tilemap tilemap;
	Body* player_body;
	Body* platform;
	Body* platform2;
	Camera2D camera;
	float delta_time;
	float fixed_delta_time;

	int screen_width;
	int screen_height;
};
