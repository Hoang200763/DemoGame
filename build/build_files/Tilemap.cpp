#include "Tilemap.h"

tson::Tileson Tilemap::m_tileson;

bool Tilemap::Load(const std::string& path)
{
	m_map = m_tileson.parse(fs::path(path));
	if (m_map->getStatus() == tson::ParseStatus::OK)
	{
		for (const auto& i : m_map->getTilesets())
		{
			std::string spath = i.getFullImagePath().string();
			m_tilesets.insert(std::pair<std::string, Texture2D>{spath,
				LoadTexture(spath.c_str())});
		}
	}
	else
	{
		return false;
	}
	return true;
}

Tilemap::~Tilemap()
{
	for (const auto& i : m_tilesets)
	{
		if (IsTextureValid(i.second)) UnloadTexture(i.second);
	}
}

bool Tilemap::GetTileLayer(const std::string& layer_name, std::function<void(const std::tuple<int, int>&, tson::Tile*)> it)
{
	tson::Layer* layer = m_map->getLayer(layer_name);
	if (layer == nullptr)
	{
		return false;
	}
	if (layer->getType() != tson::LayerType::TileLayer)
	{
		return false;
	}
	for (const auto& tile_data : layer->getTileData())
	{
		it(tile_data.first, tile_data.second);
	}
	return true;
}

void Tilemap::Draw(Vector2 position)
{
	for (const auto& layer : m_map->getLayers())
	{
		for (const auto& tile_data : layer.getTileData())
		{
			tson::Tile* tile = tile_data.second;

			tson::Vector2i p = tile->getPositionInTileUnits(tile_data.first);

			tson::Rect tr = tile->getDrawingRect();
			Rectangle tex_rect = { tr.x, tr.y, tr.width, tr.height };

			float rotation = 0.0f;
			tson::Vector2f dest_position = tile->getPosition(tile_data.first);
			tson::Vector2i tile_size = tile->getTileSize();
			Rectangle dest_rect = {
				position.x + dest_position.x + tile_size.x / 2, //compensate for the changed origin point
				position.y + dest_position.y + tile_size.y / 2,
				tile_size.x,
				tile_size.y
			};

			tson::TileFlipFlags flip_flags = tile->getFlipFlags();
			bool dflip = (uint32_t)flip_flags & tson::FLIPPED_DIAGONALLY_FLAG;
			bool hflip = (uint32_t)flip_flags & tson::FLIPPED_HORIZONTALLY_FLAG;
			bool vflip = (uint32_t)flip_flags & tson::FLIPPED_VERTICALLY_FLAG;
			if (dflip) //flip vertically and rotate by 90
			{
				rotation = 90.0f;
				bool temp = hflip;
				hflip = vflip;
				vflip = !temp;
				// the implementation for flipping does not account for tiles that have different width and height
			}
			if (hflip)
			{
				tex_rect.width = -tile_size.x;
			}
			if (vflip)
			{
				tex_rect.height = -tile_size.y;
			}

			DrawTexturePro(
				m_tilesets.at(tile->getTileset()->getFullImagePath().string()),
				tex_rect,
				dest_rect,
				{ (float)tile_size.x / 2, (float)tile_size.y / 2 },
				rotation,
				WHITE
			);
		}
	}
}