#include "UUID.h"

static std::random_device s_random_device;
static std::mt19937_64 s_engine(s_random_device());
static std::uniform_int_distribution<uint64_t> s_uniform_distribution;

static uint64_t Random()
{
	return s_uniform_distribution(s_engine);
}

UUID::UUID()
	: m_UUID(Random())
{}

UUID::UUID(uint64_t id)
	: m_UUID(id)
{}