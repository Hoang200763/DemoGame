#pragma once
#include "Player.h"
#include "Physics.h"
#include "raylib.h"
#include <vector>
#include <unordered_map>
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
	Body* player_body;
	Camera2D camera;
	float delta_time;
	float fixed_delta_time;
	Tilemap tilemap;

	int screen_width;
	int screen_height;
};
