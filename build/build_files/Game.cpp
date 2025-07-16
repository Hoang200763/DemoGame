#include <raylib.h>
#include "resource_dir.h"
#include "Game.h"

Game::Game()
	: m_player({ 320.0f, 0.0f }, 50, 10)
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(640, 480, "Hello Raylib");
	SearchAndSetResourceDir("resources");
	fixed_delta_time = 1.0f / 60.0f;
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
		m_player.Update(dt);
		delta_time -= dt;
	}
}

void Game::Draw()
{
	BeginDrawing();

	ClearBackground(BLACK);

	m_player.Draw();

	EndDrawing();
}