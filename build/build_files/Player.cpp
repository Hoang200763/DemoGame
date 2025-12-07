#include "Player.h"
#include <raylib.h>
#include "Physics.h"
#include <iostream>

Player::Player()
	: m_body({ 320.0f, 0.0f }, new CollisionCircle(50), 10)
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
}

void Player::Draw()
{
	m_body.Draw(BLUE);
}
