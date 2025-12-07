#include "Physics.h"
#include <raylib.h>
#include <raymath.h>
#include <math.h>

CollisionRect::CollisionRect(Vector2 size)
{
	m_size = size;
}
void CollisionRect::Draw(Vector2 pos, Color color)
{
	DrawRectangleV(pos, m_size, color);
}

CollisionCircle::CollisionCircle(float radius)
{
	m_radius = radius;
}
void CollisionCircle::Draw(Vector2 pos, Color color)
{
	DrawCircleV(pos, m_radius, color);
}

Body::Body(Vector2 pos, CollisionShape* shape, float mass)
	: 
	m_pos(pos),
	m_vel({0.0f, 0.0f}),
	m_acc({0.0f, 0.0f}),
	m_sum_forces({ 0.0f, 0.0f }),
	m_mass(mass),
	m_shape(shape)
{
	if (m_mass == 0)
	{
		m_inv_mass = 0;
	}
	else
	{
		m_inv_mass = 1 / m_mass;
	}
	m_restitution = 0;
}

void Body::UpdateBody(float dt)
{
	m_sum_forces = { 0.0f, 0.0f };
	for (auto i : m_forces)
	{
		m_sum_forces = Vector2Add(m_sum_forces, i);
	}
	m_forces.clear();
	m_acc = Vector2Scale(m_sum_forces, m_inv_mass);
	m_vel = Vector2Add(m_vel, Vector2Scale(m_acc, dt));
	m_pos = Vector2Add(m_pos, Vector2Scale(m_vel, dt));
}

void Body::AddForce(Vector2 force)
{
	m_forces.push_back(force);
}

void Body::Gravity()
{
	this->AddForce({0.0f, m_mass*gravity});
}

// Study this (copied from Stack Overflow)
static Vector2 RotatePoint(Vector2 point, Vector2 pivot, float rad) 
{
	float s = sin(rad);
	float c = cos(rad);

	// translate point back to origin:
	point.x -= pivot.x;
	point.y -= pivot.y;

	// rotate point
	float xnew = point.x * c - point.y * s;
	float ynew = point.x * s + point.y * c;

	// translate point back:
	point.x = xnew + pivot.x;
	point.y = ynew + pivot.y;

	return point;
}

static void DrawArrow(Vector2 start_point, Vector2 end_point, float arrow_length, Color color)
{
	// y = ax + b
	// a = rise / run
	// b = y - ax = y - (rise * x) / run
	float a = (end_point.y - start_point.y) / (end_point.x - start_point.x);
	float b = start_point.y - a * end_point.x;
	Vector2 line = Vector2Subtract(end_point, start_point);
	Vector2 p = Vector2Scale(Vector2Normalize(line), arrow_length);
	Vector2 arrow_arm_along_line = Vector2Subtract(end_point, p);
	DrawLineV(start_point, end_point, color);
	DrawLineV(end_point, RotatePoint(arrow_arm_along_line, end_point, PI / 6), color);
	DrawLineV(end_point, RotatePoint(arrow_arm_along_line, end_point, -PI / 6), color);
}

void Body::Draw(Color color)
{
	m_shape->Draw(m_pos, color);
	DrawArrow({ m_pos }, Vector2Add(m_pos, m_vel), 10.0f, GREEN);
	DrawArrow({ m_pos }, Vector2Add(m_pos, m_acc), 10.0f, RED);
}
