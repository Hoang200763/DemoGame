#include "Player.h"
#include <raylib.h>
#include "Physics.h"
#include <iostream>
#include <raymath.h>

Player::Player(Vector2 pos, float rad, float mass)
	: m_body(pos, new CollisionCircle(rad), mass)
{
}


void Player::Update(float dt)
{
	m_body.Gravity();
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		Vector2 mouse_to_player = 
			Vector2Subtract({(float)GetScreenWidth()/2.0f, (float)GetScreenHeight()/2.0f},
				GetMousePosition());
		m_body.AddForce(Vector2Scale(mouse_to_player, 100.0f));
	}

	m_body.UpdateBody(dt);
	std::cout << GetFPS() << std::endl;
}

void Player::Draw()
{
	m_body.Draw(BLUE);
}

Vector2 Player::GetPos()
{
	return m_body.GetPos();
}
