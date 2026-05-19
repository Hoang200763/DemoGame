#pragma once
#include "Player.h"
#include "Physics.h"
#include "raylib.h"
#include <vector>
#include <unordered_map>
#include "tileson.h"

class Game
{
public:
	Game();
	~Game();
	void Update();
	void Draw();
	void Shutdown();

private:
	World world;
	Body* player_body;
	Camera2D camera;
	float delta_time;
	float fixed_delta_time;
	tson::Tileson t;
	std::unique_ptr<tson::Map> map;
	std::unordered_map<std::string, Texture2D> tilesets;

	int screen_width;
	int screen_height;
};
