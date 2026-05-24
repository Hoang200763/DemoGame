#pragma once
#include <raylib.h>
#include <memory>
#include <vector>
#include <functional>
#include <map>
#include "UUID.h"

#define gravity 100

enum CollisionShapeType
{
	CIRCLE,
	RECT
};

class CollisionShape
{
public:
	CollisionShape() = default;
	virtual void Draw(Vector2 pos, Color color) = 0;
	virtual CollisionShapeType GetType() = 0;
	virtual ~CollisionShape() = default;
};

class CollisionRect : public CollisionShape
{
public:
	CollisionRect(Vector2 size);
	void Draw(Vector2 pos, Color color) override;
	Vector2 GetSize() { return m_size; };
	CollisionShapeType GetType() override { return RECT; };
private:
	Vector2 m_size;
};

class CollisionCircle : public CollisionShape
{
public:
	CollisionCircle(float radius);
	void Draw(Vector2 pos, Color color) override;
	float GetRadius() { return m_radius; };
	CollisionShapeType GetType() override { return CIRCLE; };
private:
	float m_radius;
};



enum BodyType
{
	STATIC,
	KINEMATIC,
	DYNAMIC
};

class Body
{
public:
	Body(Vector2 pos, CollisionShape* shape, float mass, BodyType type, float restitution = 0);
	void AddForce(Vector2 force);
	void EnableGravity();
	void DisableGravity();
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
	void UpdateBody(float dt);
	void Integrate(float dt);
	float m_g;
	float m_mass;
	float m_inv_mass;
	const BodyType m_type;
	float m_restitution;
	Vector2 m_pos;
	Vector2 m_vel;
	Vector2 m_acc;
	Vector2 m_sum_forces;
	std::unique_ptr<CollisionShape> m_shape;
	std::vector<Vector2> m_forces;

	friend class World;
};


struct CollisionData
{
	Body* a;
	Body* b;
	Vector2 normal;
	float penetration;
};

class World
{
public:
	World()
	{
	};
	Body* AddBody(Vector2 pos, CollisionShape* shape, float mass, bool is_kinematic = false, float restitution = 0); //How to prevent the passing of dangling pointers
	void UpdateWorld(float dt); //Collision detection happens before or after
	void DrawBodies(); // Debug purposes

private:
	/*
	1. We are storing pointers to bodies to avoid dangling pointers when std::vector or std::unordered_map get resized 
	2. UUIDs are possibly redundant since we can use pointer as the object's id
	*/

	std::vector<std::unique_ptr<Body>> m_static_bodies;
	std::vector<std::unique_ptr<Body>> m_kinematic_bodies;
	std::vector<std::unique_ptr<Body>> m_dynamic_bodies;

	std::vector<std::pair<Body*, Body*>> GetPairs()
	{
		std::vector<std::pair<Body*, Body*>> ret;

		for (int i = 0; i < m_dynamic_bodies.size(); i++)
		{
			for (int j = i+1; j < m_dynamic_bodies.size(); j++)
			{
				ret.push_back(std::pair<Body*, Body*> {m_dynamic_bodies[i].get(), m_dynamic_bodies[j].get()});
			}
		}

		for (int i = 0; i < m_dynamic_bodies.size(); i++)
		{
			for (int j = 0; j < m_static_bodies.size(); j++)
			{
				ret.push_back(std::pair<Body*, Body*> {m_dynamic_bodies[i].get(), m_static_bodies[j].get()});
			}
		}

		for (int i = 0; i < m_dynamic_bodies.size(); i++)
		{
			for (int j = 0; j < m_kinematic_bodies.size(); j++)
			{
				ret.push_back(std::pair<Body*, Body*> {m_dynamic_bodies[i].get(), m_kinematic_bodies[j].get()});
			}
		}

		return ret;
	}

	friend class BroadPhase;
};

class Listener
{
public:
	
private:

};

//
//class World
//{
//public:
//	Body* AddBody(Vector2 pos, CollisionShape* shape, float mass, BodyType type);
//	void UpdateBodies(); //check collision, resolve, update position
//
//private:
//
//	std::vector<std::unique_ptr<Body>> m_bodies;
//};