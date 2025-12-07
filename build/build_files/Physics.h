#pragma once
#include <raylib.h>
#include <memory>
#include <vector>
#define gravity 100

//TODO: More types of body (dynamic, static, ...) like unity.
// 

class World
{

};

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
	Vector2 GetSize() { return m_size; }
private:
	Vector2 m_size;
};

class CollisionCircle : public CollisionShape
{
public:
	CollisionCircle(float radius);
	void Draw(Vector2 pos, Color color) override;
	float GetRadius() { return m_radius; }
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
	void Draw(Color color); //TODO: Move this function elsewhere, reducing coupling.
	Vector2 GetPosition() const { return m_pos; };
	const std::unique_ptr<CollisionShape>& GetShape() const { return m_shape; };
	float GetMass() const { return m_mass; };
	float GetInvMass() const { return m_inv_mass; };
	Vector2 GetVelocity() const { return m_vel; };
	void SetVelocity(Vector2 vel) { m_vel = vel; };
	float GetRestitution() const { return m_restitution; };
	void SetPosition(Vector2 pos) { m_pos = pos; };

private:
	float m_mass;
	float m_inv_mass;
	float m_restitution;
	Vector2 m_pos;
	Vector2 m_vel;
	Vector2 m_acc;
	Vector2 m_sum_forces;
	std::unique_ptr<CollisionShape> m_shape;
	std::vector<Vector2> m_forces;
};
