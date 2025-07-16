#include "Player.h"
#include <raylib.h>
#include "Physics.h"
#include <iostream>

Player::Player(Vector2 pos, float rad, float mass)
	: m_body(pos, new CollisionCircle(rad), mass)
{
}


void Player::Update(float dt)
{
	m_body.Gravity();
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		m_body.AddForce({ 0.0f, -50000.0f });
	}

	m_body.UpdateBody(dt);
	std::cout << GetFPS() << std::endl;
}

void Player::Draw()
{
	m_body.Draw(BLUE);
}
