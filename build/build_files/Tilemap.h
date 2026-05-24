#pragma once
#include <string>
#include <tileson.h>
#include <raylib.h>
#include <memory>
#include <functional>

//TODO: Implement image layer, parallax,...

class Tilemap
{
public:
	Tilemap() = default;
	~Tilemap();

	void Draw(Vector2 position = {0, 0});
	bool Load(const std::string& path);
	bool GetTileLayer(const std::string& layer_name, std::function<void(const std::tuple<int, int>&, tson::Tile*)> it);
private:
	std::unique_ptr<tson::Map> m_map;
	static tson::Tileson m_tileson;
	std::unordered_map<std::string, Texture2D> m_tilesets; //Perhaps find some better way to store tilesets? Would batch them together into a big texture would improve performance? Or find the tiles that are actually used?
};
