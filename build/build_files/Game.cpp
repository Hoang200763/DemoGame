#include <iostream>
#include <raylib.h>
#include "resource_dir.h"
#include "Game.h"
#include <raymath.h>
#include <assert.h>

Game::Game():
	delta_time(0.0f)
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(640, 480, "Hello Raylib");
	SearchAndSetResourceDir("resources");
	fixed_delta_time = 1.0f / 60.0f;

	world.AddBody({ 120, 240 }, new CollisionRect{ {400.0f, 50.0f} }, 0.0f);
	world.AddBody({ 320, 100 }, new CollisionCircle{ 50.0f }, 10.0f)->EnableGravity();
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

		world.UpdateWorld(dt);		
	}
}

void Game::Draw()
{
	BeginDrawing();
	ClearBackground(BLACK);
	world.DrawBodies();

	EndDrawing();
}