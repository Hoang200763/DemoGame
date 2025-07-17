#include <raylib.h>
#include "resource_dir.h"
#include "Game.h"

Game::Game()
	: m_player({ 320.0f, 0.0f }, 50, 10),
	m_body1({ 50.0f, 300.0f }, new CollisionRect({ 480.0f, 50.0f }), 0),
	m_body2({ 500.0f, 50.0f }, new CollisionRect({ 50.0f, 500.0f }), 0),
	camera({ 0 }),
	screen_width(640),
	screen_height(480)
{
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
	InitWindow(screen_width, screen_height, "Hello Raylib");
	SearchAndSetResourceDir("resources");
	fixed_delta_time = 1.0f / 60.0f;
	camera.target = m_player.GetPos();
	camera.offset = { (float)screen_width / 2, (float)screen_height / 2 };
	camera.rotation = 0.0f;
	camera.zoom = 1.0f;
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
		camera.target = m_player.GetPos();
		delta_time -= dt;
	}
}

void Game::Draw()
{
	BeginDrawing();

	BeginMode2D(camera);

	ClearBackground(BLACK);

	m_player.Draw();
	m_body1.Draw(WHITE);
	m_body2.Draw(WHITE);

	EndMode2D();

	EndDrawing();
}