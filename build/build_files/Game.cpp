#include <iostream>
#include <raylib.h>
#include "resource_dir.h"
#include "Game.h"
#include <raymath.h>
#include <assert.h>
#include "tileson.h"
#include "BroadPhase.h"

Game::Game():
	delta_time(0.0f),
	screen_width(640),
	screen_height(480)
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(screen_width, screen_height, "Hello Raylib");
	SearchAndSetResourceDir("resources");
	fixed_delta_time = 1.0f / 60.0f;

	/*tilemap.Load("D:/DEV/DemoGame/resources/map.json");
	Vector2 size;
	tilemap.GetTileLayer("outline", [this, &size](const std::tuple<int, int>& tilepos, tson::Tile* tile)
		{
			size = { (float)tile->getTileSize().x, (float)tile->getTileSize().y };
			Vector2 pos = { std::get<0>(tilepos) * size.x, std::get<1>(tilepos) * size.y };
			world.AddBody(pos, new CollisionRect{ size }, 0);
		});*/


	Vector2 player_pos = { 320, 100 };
	float player_size = 10.0f;
	
	//std::unique_ptr<BroadPhase> bp = std::make_unique<TileBasedBroadPhase>(&world, size.x, size.y);
	std::unique_ptr<BroadPhase> bp = std::make_unique<DumBroadPhase>(&world);
	world.AddBroadPhase(std::move(bp));

	float platform_width = 400.0f;
	platform = world.AddBody({ 120, 240 }, new CollisionRect{ {platform_width, 50.0f} }, 0.0f);
	platform2 = world.AddBody({ platform->GetPosition().x + platform_width, 240}, new CollisionRect{{400.0f, 50.0f}}, 0.0f);
	player_body = world.AddBody({ 320, 100 }, new CollisionRect{ {player_size, player_size} }, 10.0f);
	player_body->EnableGravity();
	player_body->SetVelocity({ 1.0f, 0.0f });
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
		float f = 5000.0f;
		if (IsKeyDown(KEY_A)) {player_body->AddForce({ -f, 0.0f });}
		if (IsKeyDown(KEY_D)) {player_body->AddForce({ f, 0.0f });}
		if (IsKeyPressed(KEY_W)) {
			player_body->ApplyImpulse({ 0.0f, -100.0f });
		}
		if (IsKeyDown(KEY_S)) {player_body->AddForce({ 0.0f, f });}

		world.UpdateWorld(dt);	
	}
}

void Game::Draw()
{
	BeginDrawing();
	ClearBackground(BLACK);
	/*CollisionCircle* c = dynamic_cast<CollisionCircle*>(player_body->GetShape().get());
	DrawCircleV(player_body->GetPosition(), c->GetRadius(), WHITE);*/
	player_body->Draw(WHITE);
	platform->Draw(BLUE);
	platform2->Draw(RAYWHITE);
	//tilemap.Draw();
	player_body->Draw(RED);
	EndDrawing();
}