#pragma once
#include <raylib.h>
#include <memory>
#include <vector>
#define gravity 10

enum CollisionShapeType
{
	RECT,
	CIRCLE
};

class CollisionShape
{
public:
	CollisionShape() = default;
	virtual CollisionShapeType GetType() = 0;
	virtual CollisionShape* Clone() = 0;
	virtual ~CollisionShape() = default;
};

class CollisionRect : public CollisionShape
{
public:
	CollisionRect(Vector2 size);
	CollisionShapeType GetType() override;
	CollisionShape* Clone() override;
private:
	Vector2 m_size;
};

class CollisionCircle : public CollisionShape
{
public:
	CollisionCircle(float radius);
	CollisionShapeType GetType() override;
	CollisionShape* Clone() override;
private:
	float m_radius;
};

class Body
{
public:
	Body(Vector2 pos, CollisionShape* shape, float mass);
	~Body();
	void UpdateBody(float dt);
	void AddForce(Vector2 force);
	void Gravity();

	Vector2 m_pos;

private:
	float m_mass;
	Vector2 m_vel;
	Vector2 m_acc;
	Vector2 m_sum_forces;
	CollisionShape* m_shape;
	std::vector<Vector2> m_forces;
};

//void UpdatePhysics(Vector2& pos, Vector2& vel, Vector2 acc);
//void ApplyForce(Vector2& acc, Vector2 force, float mass);
//void Gravity(Vector2& acc, float mass);
