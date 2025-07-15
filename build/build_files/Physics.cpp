#include "Physics.h"
#include <raylib.h>
#include <raymath.h>

CollisionRect::CollisionRect(Vector2 size)
{
	m_size = size;
}
CollisionShapeType CollisionRect::GetType()
{
	return RECT;
}
CollisionShape* CollisionRect::Clone()
{
	return new CollisionRect(*this);
}

CollisionCircle::CollisionCircle(float radius)
{
	m_radius = radius;
}
CollisionShapeType CollisionCircle::GetType()
{
	return CIRCLE;
}
CollisionShape* CollisionCircle::Clone()
{
	return new CollisionCircle(*this);
}

Body::Body(Vector2 pos, CollisionShape* shape, float mass)
{
	m_pos = pos;
	m_vel = {0.0f, 0.0f};
	m_acc = {0.0f, 0.0f};
	m_mass = mass;
	m_shape = shape->Clone();
}

void Body::UpdateBody(float dt)
{
	m_sum_forces = { 0.0f, 0.0f };
	for (auto i : m_forces)
	{
		m_sum_forces = Vector2Add(m_sum_forces, i);
	}
	m_forces.clear();
	m_acc = Vector2Scale(m_sum_forces, 1 / m_mass);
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

Body::~Body()
{
	delete m_shape;
}