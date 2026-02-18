#include "UUID.h"
#include "Random.h"

UUID::UUID()
	: m_UUID(Random())
{}

UUID::UUID(uint64_t id)
	: m_UUID(id)
{}