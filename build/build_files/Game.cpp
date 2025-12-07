#include <iostream>
#include <raylib.h>
#include "resource_dir.h"
#include "Game.h"
#include <raymath.h>

Game::Game():
	delta_time(0.0f)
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

struct CollisionData
{
	Body& a;
	Body& b;
	float penetration;
	Vector2 normal;
};

bool CheckCollisionCircleVsCircle(CollisionData& collision_data)
{
	CollisionCircle* circle_a = dynamic_cast<CollisionCircle*>(collision_data.a.GetShape().get());
	CollisionCircle* circle_b = dynamic_cast<CollisionCircle*>(collision_data.b.GetShape().get());
	Vector2 circle_a_pos = collision_data.a.GetPosition();
	Vector2 circle_b_pos = collision_data.b.GetPosition();

	float distance_squared = Vector2DistanceSqr(circle_a_pos, circle_b_pos);
	float distance = Vector2Distance(circle_a_pos, circle_b_pos);
	float radius_sum = circle_a->GetRadius() + circle_b->GetRadius();
	float radius_sum_squared = radius_sum * radius_sum;

	if (distance_squared > radius_sum_squared)
	{
		return false;
	}

	if (distance != 0)
	{
		collision_data.penetration = radius_sum - distance;
		collision_data.normal = Vector2Scale(Vector2Subtract(circle_b_pos, circle_a_pos), 1 / distance);
		return true;
	}
	else
	{
		collision_data.penetration = circle_a->GetRadius();
		collision_data.normal = { 1.0f, 0.0f }; // Arbitrary but consistent value
		return true;
	}
}

void CheckCollisionRectangleVsRectangle(CollisionData& collision_data)
{
	CollisionRect* rect_a = dynamic_cast<CollisionRect*>(collision_data.a.GetShape().get());
	CollisionRect* rect_b = dynamic_cast<CollisionRect*>(collision_data.b.GetShape().get());
	Vector2 rect_a_pos = collision_data.a.GetPosition();
	Vector2 rect_b_pos = collision_data.b.GetPosition();

	Vector2 normal = rect_b_pos - rect_a_pos;

}


//Please make sense of this function
void ResolveCollision(CollisionData& collision_data)
{
	Vector2 relative_velocity = Vector2Subtract(collision_data.b.GetVelocity(), collision_data.a.GetVelocity());
	float vel_along_normal = Vector2DotProduct(relative_velocity, collision_data.normal);
	if (vel_along_normal > 0)
		return;
	float restitution = std::min(collision_data.a.GetRestitution(), collision_data.b.GetRestitution());
	float impulse_scalar = -(1.0f + restitution) * vel_along_normal; // Assuming restitution of 1 (perfectly elastic)
	impulse_scalar /= (collision_data.a.GetInvMass()) + (collision_data.b.GetInvMass());

	Vector2 impulse = Vector2Scale(collision_data.normal, impulse_scalar);
	collision_data.a.SetVelocity(Vector2Subtract(collision_data.a.GetVelocity(), Vector2Scale(impulse, collision_data.a.GetInvMass())));
	collision_data.b.SetVelocity(Vector2Add(collision_data.b.GetVelocity(), Vector2Scale(impulse, collision_data.b.GetInvMass())));
}

void Game::Update()
{
	delta_time = GetFrameTime();

	while (delta_time > 0) //Semi-fixed delta time
	{
		float dt = std::min(delta_time, fixed_delta_time);

		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			Vector2 mouse_pos = GetMousePosition();
			dy_bodies.push_back({ { mouse_pos.x, mouse_pos.y}, new CollisionCircle(5), 10});
		}
		if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
		{
			Vector2 mouse_pos = GetMousePosition();
			static_bodies.push_back({ { mouse_pos.x, mouse_pos.y}, new CollisionCircle(10), 0 });
		}
		
		for (int i = 0; i < dy_bodies.size(); i++)
		{
			dy_bodies[i].Gravity();
		}

		for (int i = 0; i < dy_bodies.size(); i++)
		{
			for (int j = i + 1; j < dy_bodies.size(); j++)
			{
				CollisionData col_data{ dy_bodies[i], dy_bodies[j], 0.0f, {0.0f ,0.0f } };
				if (CheckCollisionCircleVsCircle(col_data))
				{
					ResolveCollision(col_data);
				}
			}
		}

		for (int i = 0; i < dy_bodies.size(); i++)
		{
			for (int j = 0; j < static_bodies.size(); j++)
			{
				CollisionData col_data{ dy_bodies[i], static_bodies[j], 0.0f, {0.0f, 0.0f} };
				if (CheckCollisionCircleVsCircle(col_data))
				{
					ResolveCollision(col_data);
				}
			}
		}

		for (int i = 0; i < dy_bodies.size(); i++)
		{
			dy_bodies[i].UpdateBody(dt);
		}
		delta_time -= dt;
	}
}

void Game::Draw()
{
	BeginDrawing();
	ClearBackground(BLACK);

	for (int i = 0; i < dy_bodies.size(); i++)
	{
		dy_bodies[i].Draw(WHITE);
	}
	for (int i = 0; i < static_bodies.size(); i++)
	{
		static_bodies[i].Draw(GREEN);
	}

	EndDrawing();
}