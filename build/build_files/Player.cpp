#include "Player.h"
#include <raylib.h>
#include "Physics.h"
#include <iostream>

Player::Player()
	: m_body({ 320.0f, 0.0f }, new CollisionCircle(50), 10, DYNAMIC)
{
}


void Player::Update(float dt)
{

}

void Player::Draw()
{

}
