#include "BroadPhase.h"
#include "Physics.h"

static int combine(const int left, const int right)
{
	return right + left * std::pow(10, std::floor(std::log10(right)) + 1);
}

BroadPhase::BroadPhase(const World* world)
{
	m_world = world;
	m_static_bodies = world->GetStaticBodies();
	m_kinematic_bodies = world->GetKinematicBodies();
	m_dynamic_bodies = world->GetDynamicBodies();
}

const World* BroadPhase::GetWorld() const
{
	return m_world;
}

const std::vector<std::unique_ptr<Body>>* BroadPhase::GetStaticBodies() const
{
	return m_static_bodies;
}

const std::vector<std::unique_ptr<Body>>* BroadPhase::GetKinematicBodies() const
{
	return m_kinematic_bodies;
}

const std::vector<std::unique_ptr<Body>>* BroadPhase::GetDynamicBodies() const
{
	return m_dynamic_bodies;
}

void DumBroadPhase::GetPairs(std::function<void(Body* b1, Body* b2)> it)
{
	std::vector<std::pair<Body*, Body*>> ret;
	const std::vector<std::unique_ptr<Body>>* m_dynamic_bodies = GetDynamicBodies();
	const std::vector<std::unique_ptr<Body>>* m_kinematic_bodies = GetKinematicBodies();
	const std::vector<std::unique_ptr<Body>>* m_static_bodies = GetStaticBodies();

	for (int i = 0; i < m_dynamic_bodies->size(); i++)
	{
		for (int j = i + 1; j < m_dynamic_bodies->size(); j++)
		{
			ret.push_back(std::pair<Body*, Body*> {m_dynamic_bodies->at(i).get(), m_dynamic_bodies->at(j).get()});
		}
	}

	for (int i = 0; i < m_dynamic_bodies->size(); i++)
	{
		for (int j = 0; j < m_static_bodies->size(); j++)
		{
			ret.push_back(std::pair<Body*, Body*> {m_dynamic_bodies->at(i).get(), m_static_bodies->at(j).get()});
		}
	}

	for (int i = 0; i < m_dynamic_bodies->size(); i++)
	{
		for (int j = 0; j < m_kinematic_bodies->size(); j++)
		{
			ret.push_back(std::pair<Body*, Body*> {m_dynamic_bodies->at(i).get(), m_kinematic_bodies->at(j).get()});
		}
	}
	std::sort(ret.begin(), ret.end(), [](const std::pair<Body*, Body*>& a, const std::pair<Body*, Body*>& b)
		{
			float length_a = Vector2Length(Vector2Subtract(a.first->GetPosition(), a.second->GetPosition()));
			float length_b = Vector2Length(Vector2Subtract(b.first->GetPosition(), b.second->GetPosition()));
			return length_a < length_b;
		});
	for (const auto& i : ret)
	{
		it(i.first, i.second);
	}
}

TileBasedBroadPhase::TileBasedBroadPhase(const World* world, int tile_size_x, int tile_size_y)
	:BroadPhase(world), m_tile_size_x(tile_size_x), m_tile_size_y(tile_size_y)
{
	const std::vector<std::unique_ptr<Body>>* sb = GetStaticBodies();
	for (int i = 0; i < sb->size(); i++)
	{
		Body* b = (*sb)[i].get();
		int tile_position_x = std::floor(b->GetPosition().x / tile_size_x);
		int tile_position_y = std::floor(b->GetPosition().y / tile_size_y);
		m_tiles.insert(std::pair<Vector2int, Body*>({ tile_position_x, tile_position_y }, b));
	}
	//std::sort(m_tiles.begin(), m_tiles.end(), [this](const std::pair<int, Body*>& a, const std::pair<int, Body*>& b)
	//	{
	//		Vector2 dynamic_a_tile = {
	//			std::floor(a.second->GetPosition().x / m_tile_size_x),
	//			std::floor(a.second->GetPosition().y / m_tile_size_y)
	//		};
	//		float length_a = Vector2Length(Vector2Subtract(a.first->GetPosition(), a.second->GetPosition()));
	//		float length_b = Vector2Length(Vector2Subtract(b.first->GetPosition(), b.second->GetPosition()));
	//		return length_a < length_b;
	//	});
}

void TileBasedBroadPhase::GetPairs(std::function<void(Body* b1, Body* b2)> it)
{
	auto db = GetDynamicBodies();
	for (int i = 0; i < db->size(); i++)
	{
		BPDynanamicVsTileWorld((*db)[i].get(), it);
	}
}

//Check a dynamic bodies against a tile world
void TileBasedBroadPhase::BPDynanamicVsTileWorld(Body* dynamic, std::function<void(Body* b1, Body* b2)> it)
{
	Vector2 bounding_box_size = { 0 };
	if (CollisionRect* r = dynamic_cast<CollisionRect*>(dynamic->GetShape().get()))
	{
		bounding_box_size = r->GetSize();
	}
	else if (CollisionCircle* c = dynamic_cast<CollisionCircle*>(dynamic->GetShape().get()))
	{
		float radius = c->GetRadius();
		bounding_box_size = { radius, radius };
	}
	Vector2 top_left, bottom_right; //Bounding box of the dynamic object current and next position
	Vector2 next_pos = dynamic->GetNextPosition();
	Vector2 current_pos = dynamic->GetPosition();
	Vector2 direction = Vector2Subtract(next_pos, current_pos);

	if (direction.x >= 0)
	{
		top_left.x = std::floor(current_pos.x / m_tile_size_x);
		bottom_right.x = std::ceil((next_pos.x + bounding_box_size.x) / m_tile_size_x);
	}
	else
	{
		top_left.x = std::floor(next_pos.x / m_tile_size_x) - 2; // add two for the error since we are using the previous delta time i dont know how to fix this (gwen stacy)
		bottom_right.x = std::ceil((current_pos.x + bounding_box_size.x) / m_tile_size_x);
	}

	if (direction.y >= 0)
	{
		top_left.y = std::floor(current_pos.y / m_tile_size_y);
		bottom_right.y = std::ceil((next_pos.y + bounding_box_size.y) / m_tile_size_y);
	}
	else
	{
		top_left.y = std::floor(next_pos.y / m_tile_size_y) - 2;
		bottom_right.y = std::ceil((current_pos.y + bounding_box_size.y) / m_tile_size_y);
	}

	std::vector<Vector2int> list;

	for (int y2 = top_left.y; y2 < bottom_right.y; y2++)
	{
		for (int x2 = top_left.x; x2 < bottom_right.x; x2++)
		{

			Body* tile = m_tiles[{x2, y2}];
			if (tile)
			{
				list.push_back({ x2, y2 });
			}
		}
	}
	std::sort(list.begin(), list.end(), [this, dynamic](const Vector2int& a, const Vector2int& b)
		{
			Vector2int dynamic_tile = {
				std::floor(dynamic->GetPosition().x / m_tile_size_x),
				std::floor(dynamic->GetPosition().y / m_tile_size_y)
			};
			float length_a = Vector2Length(Vector2Subtract(dynamic_tile, a));
			float length_b = Vector2Length(Vector2Subtract(dynamic_tile, b));
			return length_a < length_b;
		});
	for (const auto& i : list)
	{
		it(m_tiles[i], dynamic);
	}
}