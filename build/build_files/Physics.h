#pragma once
#include <raylib.h>
#include <memory>
#include <vector>
#include <functional>
#include <map>
#include "UUID.h"
#include "BroadPhase.h"

#define gravity 150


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
	~Body() = default;
	void AddForce(Vector2 force);
	void ApplyImpulse(Vector2 impulse);
	void EnableGravity();
	void DisableGravity();
	void Draw(Color color); //TODO: Move this function elsewhere, reducing coupling.
	Vector2 GetPosition() const { return m_pos; };
	Vector2 GetNextPosition() const;
	const std::unique_ptr<CollisionShape>& GetShape() const { return m_shape; };
	float GetMass() const { return m_mass; };
	float GetInvMass() const { return m_inv_mass; };
	Vector2 GetVelocity() const { return m_vel; };
	Vector2 GetAcceleration() const { return m_acc; };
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
	float m_prev_dt; // Approximation for GetNextPostion()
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

// TODO: ADD FUNCTION FOR RETRIEVING A BODY

class World
{
public:
	World() = default;
	~World() = default;
	Body* AddBody(Vector2 pos, CollisionShape* shape, float mass, bool is_kinematic = false, float restitution = 0); //How to prevent the passing of dangling pointers
	void UpdateWorld(float dt); //Collision detection happens before or after
	void DrawBodies(); // Debug purposes
	void AddBroadPhase(std::unique_ptr<BroadPhase>& bp); // I don't know how to avoid double std::move here or anything for that matter
	const std::vector<std::unique_ptr<Body>>* GetStaticBodies() const;
	const std::vector<std::unique_ptr<Body>>* GetDynamicBodies() const;
	const std::vector<std::unique_ptr<Body>>* GetKinematicBodies() const;

private:
	/*
	1. We are storing pointers to bodies to avoid dangling pointers when std::vector or std::unordered_map get resized 
	2. UUIDs are possibly redundant since we can use pointer as the object's id
	*/


	std::vector<std::unique_ptr<Body>> m_static_bodies;
	std::vector<std::unique_ptr<Body>> m_kinematic_bodies;
	std::vector<std::unique_ptr<Body>> m_dynamic_bodies;
	std::vector<std::unique_ptr<BroadPhase>> m_broad_phases;
};