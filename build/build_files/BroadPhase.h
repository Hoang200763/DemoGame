#pragma once
#include  <vector>
#include <memory>
#include <functional>
#include <raylib.h>
#include <raymath.h>
#include <tileson.h>
#include <unordered_map>

//TODO: GETPAIRS SHOULD BE A CONST MEMBER FUNCTION, WHILE THE FUNCTION IN GETPAIRS MAY BE NOT, HOW TO SOLVE THIS CONFLICT?

class World;
class Body;

class BroadPhase
{
public:
	BroadPhase(const World* world);
	~BroadPhase() = default;
	const std::vector<std::pair<Body*, Body*>>& GetPairs();
	const World* GetWorld() const;
	const std::vector<std::unique_ptr<Body>>* GetStaticBodies() const; // TODO: THIS SHOULD BE A VECTOR OF RAW POINTERS TO BODY
	const std::vector<std::unique_ptr<Body>>* GetDynamicBodies() const;
	const std::vector<std::unique_ptr<Body>>* GetKinematicBodies() const;
private:
	const World* m_world;
	const std::vector<std::unique_ptr<Body>>* m_static_bodies;
	const std::vector<std::unique_ptr<Body>>* m_dynamic_bodies;
	const std::vector<std::unique_ptr<Body>>* m_kinematic_bodies;
	std::vector<std::pair<Body*, Body*>> m_pairs;

	virtual void SearchPairs(std::vector<std::pair<Body*, Body*>>& pair) = 0;
};

class DumBroadPhase : public BroadPhase
{
public:
	using BroadPhase::BroadPhase;
	
private:
	void SearchPairs(std::vector<std::pair<Body*, Body*>>& pair) override;
};

struct Vector2int
{
	int x, y;
	bool operator==(const Vector2int& other) const {
		return x == other.x && y == other.y;
	}
	operator Vector2() const
	{
		return { float(x), float(y) };
	}
};

namespace std
{
	template<>
	struct hash<Vector2int>
	{
		size_t operator()(const Vector2int& key) const
		{
			int combine = key.y + key.x * std::pow(10, std::floor(std::log10(key.y)) + 1);
			return hash<int>()(combine);
		}
	};
}

class TileBasedBroadPhase : public BroadPhase
{
public:
	TileBasedBroadPhase(const World* world, int tile_size_x, int tile_size_y);

private:
	void BPDynanamicVsTileWorld(Body* dynamic, std::vector<std::pair<Body*, Body*>>& pair);
	void SearchPairs(std::vector<std::pair<Body*, Body*>>& pair) override;

	std::unordered_map<Vector2int, Body*> m_tiles;
	int m_tile_size_x;
	int m_tile_size_y;
};
