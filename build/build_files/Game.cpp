#include <iostream>
#include <raylib.h>
#include "resource_dir.h"
#include "Game.h"
#include <raymath.h>
#include <assert.h>
#include "tileson.h"

Game::~Game()
{
	for (const auto& i : tilesets)
	{
		if (IsTextureValid(i.second)) UnloadTexture(i.second);	
	}
}

Game::Game():
	delta_time(0.0f),
	screen_width(640),
	screen_height(480)
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(screen_width, screen_height, "Hello Raylib");
	SearchAndSetResourceDir("resources");
	fixed_delta_time = 1.0f / 60.0f;

	map = t.parse(fs::path("D:/DEV/DemoGame/resources/map.json"));
	if (map->getStatus() == tson::ParseStatus::OK)
	{
		for (const auto& i : map->getTilesets())
		{
			//tilesets.push_back(LoadImage(i.getFullImagePath().string().c_str()));
			std::string spath = i.getFullImagePath().string();
			tilesets.insert(std::pair<std::string, Texture2D>{spath,
				LoadTexture(spath.c_str())});
		}
	}

	tson::Layer* layer = map->getLayer("outline");
	if (layer != nullptr)
	{
		for (const auto& tile_data : layer->getTileData())
		{
			const tson::Tile* tile = tile_data.second;
			const std::tuple<int, int>& tilepos = tile_data.first;
			Vector2 size = { tile->getTileSize().x, tile->getTileSize().y };
			Vector2 pos = { std::get<0>(tilepos)*size.x, std::get<1>(tilepos)*size.y };
			world.AddBody(pos, new CollisionRect{ size }, 0);

			/*tson::Layer object_group = tile->getObjectgroup();
			for (const auto& object : object_group.getObjects())
			{
				if (object.getObjectType() == tson::ObjectType::Rectangle)
				{
					tson::Vector2i position = object.getPosition();
					tson::Vector2i size = object.getSize();
					world.AddBody({ (float)position.x, (float)position.y }, new CollisionRect{ {(float)size.x, (float)size.y} }, 0);
				}
			}*/
		}
	}
	Vector2 player_pos = { 320, 100 };
	float player_size = 50.0f;

	camera = { 0 };
	camera.target = player_pos;
	camera.offset = { screen_width / 2.0f, screen_height / 2.0f };
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;

	world.AddBody({ 120, 240 }, new CollisionRect{ {400.0f, 50.0f} }, 0.0f);
	player_body = world.AddBody({ 320, 100 }, new CollisionCircle{ player_size }, 10.0f);
	player_body->EnableGravity();
}

void Game::Shutdown()
{ 
	CloseWindow();
}


void Game::Update()
{
	delta_time = GetFrameTime();

	while (delta_time > 0) //Semi-fixed delta time
	{
		float dt = std::min(delta_time, fixed_delta_time);
		delta_time -= dt;
		//camera.target = player_body->GetPosition();
		//float f = 5000.0f;
		//if (IsKeyDown(KEY_A)) {player_body->AddForce({ -f, 0.0f });}
		//if (IsKeyDown(KEY_D)) {player_body->AddForce({ f, 0.0f });}
		//if (IsKeyDown(KEY_W)) {player_body->AddForce({ 0.0f, -f });}
		//if (IsKeyDown(KEY_S)) {player_body->AddForce({ 0.0f, f });}

		world.UpdateWorld(dt);		
	}
}

void Game::Draw()
{
	BeginDrawing();
	ClearBackground(BLACK);
	//BeginMode2D(camera);
		for (const auto& layer : map->getLayers())
		{
			for (const auto& tile_data : layer.getTileData())
			{
				tson::Tile* tile = tile_data.second;

				tson::Vector2i p = tile->getPositionInTileUnits(tile_data.first);

				tson::Rect tr = tile->getDrawingRect();
				Rectangle tex_rect = {tr.x, tr.y, tr.width, tr.height};
				
				float rotation = 0.0f;
				tson::Vector2f dest_position = tile->getPosition(tile_data.first);
				tson::Vector2i tile_size = tile->getTileSize();
				Rectangle dest_rect = {
					dest_position.x + tile_size.x / 2, //compensate for the changed origin point
					dest_position.y + tile_size.y / 2,
					tile_size.x,
					tile_size.y
				};

				tson::TileFlipFlags flip_flags = tile->getFlipFlags();
				bool dflip = (uint32_t)flip_flags & tson::FLIPPED_DIAGONALLY_FLAG;
				bool hflip = (uint32_t)flip_flags & tson::FLIPPED_HORIZONTALLY_FLAG;
				bool vflip = (uint32_t)flip_flags & tson::FLIPPED_VERTICALLY_FLAG;
				if (dflip) //flip vertically and rotate by 90
				{
					rotation = 90.0f;
					bool temp = hflip;
					hflip = vflip;
					vflip = !temp;
					// the implementation for flipping does not account for tiles that have different width and height
				}
				if (hflip)
				{
					tex_rect.width = -tile_size.x;
				}
				if (vflip)
				{
					tex_rect.height = -tile_size.y;
				}

				DrawTexturePro(
					tilesets.at(tile->getTileset()->getFullImagePath().string()),
					tex_rect,
					dest_rect,
					{(float)tile_size.x/2, (float)tile_size.y/2},
					rotation,
					WHITE
				);
			}
		}

		world.DrawBodies();
	//EndMode2D();

	EndDrawing();
}