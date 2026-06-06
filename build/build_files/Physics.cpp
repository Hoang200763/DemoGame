#include "Physics.h"
#include <raylib.h>
#include <raymath.h>
#include <math.h>
#include "BroadPhase.h"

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

Body::Body(Vector2 pos, CollisionShape* shape, float mass, BodyType type, float restitution)
	: 
	m_pos(pos),
	m_vel({0.0f, 0.0f}),
	m_acc({0.0f, 0.0f}),
	m_sum_forces({ 0.0f, 0.0f }),
	m_mass(mass),
	m_shape(shape),
	m_type(type),
	m_restitution(restitution),
	m_prev_dt (60.0f)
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
	EnableGravity();
}

Vector2 Body::GetNextPosition() const
{
	Vector2 sum_forces = { 0.0f, 0.0f };
	sum_forces = Vector2Add(sum_forces, { 0.0f, m_mass * m_g });
	for (const auto& i : m_forces)
	{
		sum_forces = Vector2Add(sum_forces, i);
	}
	Vector2 acc = Vector2Scale(sum_forces, m_inv_mass);
	Vector2 vel = Vector2Add(m_vel, Vector2Scale(acc, m_prev_dt));
	Vector2 pos = Vector2Add(m_pos, Vector2Scale(vel, m_prev_dt));

	return pos;
}

void Body::Integrate(float dt)
{
	m_vel = Vector2Add(m_vel, Vector2Scale(m_acc, dt));
	m_pos = Vector2Add(m_pos, Vector2Scale(m_vel, dt));
}

void Body::UpdateBody(float dt)
{
	m_sum_forces = { 0.0f, 0.0f };
	this->AddForce({ 0.0f, m_mass * m_g });
	for (auto i : m_forces)
	{
		m_sum_forces = Vector2Add(m_sum_forces, i);
	}
	m_forces.clear();
	m_acc = Vector2Scale(m_sum_forces, m_inv_mass);
	Integrate(dt);
	m_prev_dt = dt;
}

void Body::AddForce(Vector2 force)
{
	m_forces.push_back(force);
}

void Body::EnableGravity()
{
	m_g = gravity;
}

void Body::DisableGravity()
{
	m_g = 0;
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

// Helper functions

static void PositionalCorrection(CollisionData col_data)
{
	const float percent = 0.4;
	const float slop = 0.05;
	Vector2 correction = Vector2Scale(col_data.normal,
		(std::max(col_data.penetration - slop, 0.0f) / (col_data.a->GetInvMass() + col_data.b->GetInvMass())) * percent);
	col_data.a->SetPosition(col_data.a->GetPosition() - (Vector2Scale(correction, col_data.a->GetInvMass())));
	col_data.b->SetPosition(col_data.b->GetPosition() + (Vector2Scale(correction, col_data.b->GetInvMass())));
}

static bool CheckCollisionCircleVsCircle(CollisionData& collision_data)
{
	CollisionCircle* circle_a = dynamic_cast<CollisionCircle*>(collision_data.a->GetShape().get());
	CollisionCircle* circle_b = dynamic_cast<CollisionCircle*>(collision_data.b->GetShape().get());
	Vector2 circle_a_pos = collision_data.a->GetPosition();
	Vector2 circle_b_pos = collision_data.b->GetPosition();

	float distance_squared = Vector2DistanceSqr(circle_a_pos, circle_b_pos);
	float distance = Vector2Distance(circle_a_pos, circle_b_pos);
	float radius_sum = circle_a->GetRadius() + circle_b->GetRadius();
	float radius_sum_squared = radius_sum * radius_sum;

	if (distance_squared > radius_sum_squared)
	{
		return false;
	}

	if (distance != 0)
	{
		collision_data.penetration = radius_sum - distance;
		collision_data.normal = Vector2Normalize(Vector2Subtract(circle_b_pos, circle_a_pos));
		return true;
	}
	else
	{
		collision_data.penetration = circle_a->GetRadius();
		collision_data.normal = { 1.0f, 0.0f }; // Arbitrary but consistent value
		return true;
	}
}

static bool CheckCollisionRectangleVsRectangle(CollisionData& collision_data)
{
	CollisionRect* rect_a = dynamic_cast<CollisionRect*>(collision_data.a->GetShape().get());
	CollisionRect* rect_b = dynamic_cast<CollisionRect*>(collision_data.b->GetShape().get());
	Vector2 rect_a_pos = collision_data.a->GetPosition();
	Vector2 rect_b_pos = collision_data.b->GetPosition();

	Vector2 n = Vector2Add(rect_b_pos, Vector2Scale(rect_b->GetSize(), 0.5f)) -
		Vector2Add(rect_a_pos, Vector2Scale(rect_a->GetSize(), 0.5f));
	float a_half_width = rect_a->GetSize().x / 2;
	float b_half_width = rect_b->GetSize().x / 2;
	float x_overlap = a_half_width + b_half_width - abs(n.x);
	if (x_overlap > 0)
	{
		float a_half_height = rect_a->GetSize().y / 2;
		float b_half_height = rect_b->GetSize().y / 2;
		float y_overlap = a_half_height + b_half_height - abs(n.y);
		if (y_overlap > 0)
		{
			if (x_overlap < y_overlap)
			{
				if (n.x < 0)
				{
					collision_data.normal = { -1.0f, 0.0f };
				}
				else
				{
					collision_data.normal = { 1.0f, 0.0f };
				}
				collision_data.penetration = x_overlap;
				return true;
			}
			else
			{
				if (n.y < 0)
				{
					collision_data.normal = { 0.0f, -1.0f };
				}
				else
				{
					collision_data.normal = { 0.0f, 1.0f };
				}
				collision_data.penetration = y_overlap;
				return true;
			}
		}
	}
	return false;
}

static bool CheckCollisionRectangleVsCircle(CollisionData& collision_data)
{
	CollisionRect* rect;
	Body* b_rect;
	CollisionCircle* circle;
	Body* b_circle;
	if (rect = dynamic_cast<CollisionRect*>(collision_data.a->GetShape().get()))
	{
		b_rect = collision_data.a;
		circle = dynamic_cast<CollisionCircle*>(collision_data.b->GetShape().get());
		b_circle = collision_data.b;
		// Swapping to avoid unknown bug :((((
		Body* temp = collision_data.a;
		collision_data.a = collision_data.b;
		collision_data.b = temp;
	}
	else
	{
		rect = dynamic_cast<CollisionRect*>(collision_data.b->GetShape().get());
		b_rect = collision_data.b;
		circle = dynamic_cast<CollisionCircle*>(collision_data.a->GetShape().get());
		b_circle = collision_data.a;
	}

	Vector2 closest;
	closest.x = std::max(b_rect->GetPosition().x,
		std::min(b_circle->GetPosition().x, b_rect->GetPosition().x + rect->GetSize().x)); // clamping circle's x position to the rectangle's
	float x_overlap = circle->GetRadius() - std::abs(closest.x - b_circle->GetPosition().x);

	if (x_overlap > 0)
	{
		closest.y = std::max(b_rect->GetPosition().y,
			std::min(b_circle->GetPosition().y, b_rect->GetPosition().y + rect->GetSize().y)); // clamping
		float y_overlap = circle->GetRadius() - std::abs(closest.y - b_circle->GetPosition().y);
		if (y_overlap > 0)
		{
			Vector2 normal = Vector2Subtract(b_circle->GetPosition(), closest);
			collision_data.normal = Vector2Negate(Vector2Normalize(normal));
			collision_data.penetration = circle->GetRadius() - Vector2Length(normal);
			return true;
		}
	}
	return false;
}

//Please make sense of this function
static void ResolveCollision(CollisionData& collision_data)
{
	Vector2 relative_velocity = Vector2Subtract(collision_data.b->GetVelocity(), collision_data.a->GetVelocity());
	float vel_along_normal = Vector2DotProduct(relative_velocity, collision_data.normal);
	if (vel_along_normal > 0)
		return;
	float restitution = std::min(collision_data.a->GetRestitution(), collision_data.b->GetRestitution());
	float impulse_scalar = -(1.0f + restitution) * vel_along_normal;
	impulse_scalar /= (collision_data.a->GetInvMass()) + (collision_data.b->GetInvMass());

	Vector2 impulse = Vector2Scale(collision_data.normal, impulse_scalar);
	collision_data.a->SetVelocity(Vector2Subtract(collision_data.a->GetVelocity(), Vector2Scale(impulse, collision_data.a->GetInvMass())));
	collision_data.b->SetVelocity(Vector2Add(collision_data.b->GetVelocity(), Vector2Scale(impulse, collision_data.b->GetInvMass())));
}

static bool CheckCollision(CollisionData& col_data)
{
	CollisionShapeType a_type = col_data.a->GetShape()->GetType();
	CollisionShapeType b_type = col_data.b->GetShape()->GetType();
	if (a_type == b_type)
	{
		if (a_type == RECT)
		{
			return CheckCollisionRectangleVsRectangle(col_data);
		}
		else
		{
			return CheckCollisionCircleVsCircle(col_data);
		}
	}
	else
	{
		return CheckCollisionRectangleVsCircle(col_data);
	}
}

///

Body* World::AddBody(Vector2 pos, CollisionShape* shape, float mass, bool is_kinematic, float restitution)
{
	BodyType bt;
	if (mass == 0)
	{
		if (is_kinematic == true) 
		{ 
			bt = KINEMATIC;
			m_kinematic_bodies.push_back(std::make_unique<Body>(pos, shape, mass, KINEMATIC, restitution));
			return m_kinematic_bodies.back().get();
		}
		else
		{
			bt = STATIC;
			m_static_bodies.push_back(std::make_unique<Body>(pos, shape, mass, STATIC, restitution));
			return m_static_bodies.back().get();
		}
	}
	else
	{
		bt = DYNAMIC;
		m_dynamic_bodies.push_back(std::make_unique<Body>(pos, shape, mass, DYNAMIC, restitution));
		return m_dynamic_bodies.back().get();
	}
}

void World::UpdateWorld(float dt)
{
	//std::vector<std::pair<Body*, Body*>> pairs = GetPairs();

	for (const auto& i : m_broad_phases)
	{
		i->GetPairs([this](Body* b1, Body* b2) {
				CollisionData col_data = { b1, b2, 0, 0 };
				CheckCollision(col_data);
				ResolveCollision(col_data);
				PositionalCorrection(col_data);
			});
	}

	//for (int i = 0; i < pairs.size(); i++)
	//{
	//	CollisionData col_data = { pairs[i].first, pairs[i].second, 0, 0};
	//	CheckCollision(col_data);
	//	ResolveCollision(col_data);
	//	PositionalCorrection(col_data);
	//}

	for (auto it = m_dynamic_bodies.begin(); it != m_dynamic_bodies.end(); it++)
	{
		it->get()->UpdateBody(dt);
	}
	for (auto it = m_kinematic_bodies.begin(); it != m_kinematic_bodies.end(); it++)
	{
		it->get()->Integrate(dt);
	}
}

const std::vector<std::unique_ptr<Body>>* World::GetStaticBodies() const
{
	return &m_static_bodies;
}

const std::vector<std::unique_ptr<Body>>* World::GetKinematicBodies() const
{
	return &m_kinematic_bodies;
}

const std::vector<std::unique_ptr<Body>>* World::GetDynamicBodies() const
{
	return &m_dynamic_bodies;
}

void World::AddBroadPhase(std::unique_ptr<BroadPhase>& bp)
{
	m_broad_phases.push_back(std::move(bp));
}

void World::DrawBodies()
{
	for (int i = 0; i < m_static_bodies.size(); i++)
	{
		m_static_bodies[i]->Draw(WHITE);
	}
	for (int i = 0; i < m_kinematic_bodies.size(); i++)
	{
		m_kinematic_bodies[i]->Draw(YELLOW);
	}
	for (int i = 0; i < m_dynamic_bodies.size(); i++)
	{
		m_dynamic_bodies[i]->Draw(GREEN);
	}
}
