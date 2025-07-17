#pragma once

#include <raylib.h>
#include "Physics.h"
#include <memory>

class Player
{
public:
	Player(Vector2 pos, float rad, float mass);
	~Player() = default;
	void Update(float dt);
	void Draw();
	Vector2 GetPos();

private:
	Body m_body;
};