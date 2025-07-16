#pragma once
#include <raylib.h>
#include <memory>
#include <vector>
#define gravity 10

class CollisionShape
{
public:
	CollisionShape() = default;
	virtual void Draw(Vector2 pos, Color color) = 0;
	virtual ~CollisionShape() = default;
};

class CollisionRect : public CollisionShape
{
public:
	CollisionRect(Vector2 size);
	void Draw(Vector2 pos, Color color) override;
private:
	Vector2 m_size;
};

class CollisionCircle : public CollisionShape
{
public:
	CollisionCircle(float radius);
	void Draw(Vector2 pos, Color color) override;
private:
	float m_radius;
};

class Body
{
public:
	Body(Vector2 pos, CollisionShape* shape, float mass);
	void UpdateBody(float dt);
	void AddForce(Vector2 force);
	void Gravity();
	void Draw(Color color); //For debug purposes

	Vector2 m_pos;

private:
	float m_mass;
	Vector2 m_vel;
	Vector2 m_acc;
	Vector2 m_sum_forces;
	std::unique_ptr<CollisionShape> m_shape;
	std::vector<Vector2> m_forces;
};
