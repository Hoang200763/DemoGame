#include "Player.h"
#include <raylib.h>
#include "Physics.h"
#include <iostream>

Player::Player(Vector2 pos, int rad, float mass)
{
	CollisionCircle c(rad);
	m_body = new Body(pos, &c, mass);
}

Player::~Player()
{
	delete m_body;
}

void Player::Update(float dt)
{
	m_body->Gravity();
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
	{
		m_body->AddForce({ 0.0f, -50000.0f });
	}

	m_body->UpdateBody(dt);
	std::cout << GetFPS() << std::endl;
}

void Player::Draw()
{
	DrawCircleV(m_body->m_pos, 50, BLUE); //Hard-coded the radius, how to get the radius without breaking encapsulation?
}
