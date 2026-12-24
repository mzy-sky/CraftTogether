// CraftWorld - deterministic hashing implementation (splitmix64 based).

#include "CraftDeterministic.h"

namespace
{
	constexpr uint64 CraftGoldenGamma = 0x9E3779B97F4A7C15ULL;
	constexpr uint64 CraftMixMulA = 0xBF58476D1CE4E5B9ULL;
	constexpr uint64 CraftMixMulB = 0x94D049BB133111EBULL;

	constexpr uint64 CraftAxisMulX = 0xD6E8FEB86659FD93ULL;
	constexpr uint64 CraftAxisMulY = 0xA0761D6478BD642FULL;
	constexpr uint64 CraftAxisMulZ = 0xE7037ED1A0B428DBULL;

	FORCEINLINE uint64 AxisTerm(int32 Coordinate, uint64 Multiplier)
	{
		return static_cast<uint64>(static_cast<int64>(Coordinate)) * Multiplier;
	}
}

uint64 FCraftDeterministic::Mix(uint64 Value)
{
	Value += CraftGoldenGamma;
	Value = (Value ^ (Value >> 30)) * CraftMixMulA;
	Value = (Value ^ (Value >> 27)) * CraftMixMulB;
	return Value ^ (Value >> 31);
}

uint64 FCraftDeterministic::MakeKey(uint64 WorldSeed, int32 Layer, const FIntVector& Cell)
{
	uint64 Key = Mix(WorldSeed ^ (static_cast<uint64>(static_cast<uint32>(Layer)) * CraftGoldenGamma));
	Key = Mix(Key ^ AxisTerm(Cell.X, CraftAxisMulX));
	Key = Mix(Key ^ AxisTerm(Cell.Y, CraftAxisMulY));
	return Mix(Key ^ AxisTerm(Cell.Z, CraftAxisMulZ));
}

uint32 FCraftDeterministic::HashToUInt32(uint64 Key, uint32 Salt)
{
	const uint64 Mixed = Mix(Key ^ (static_cast<uint64>(Salt) * CraftGoldenGamma));
	return static_cast<uint32>(Mixed >> 32);
}

float FCraftDeterministic::HashToUnitFloat(uint64 Key, uint32 Salt)
{
	// 24 bits of mantissa => every value is exactly representable as float.
	return static_cast<float>(HashToUInt32(Key, Salt) >> 8) * (1.0f / 16777216.0f);
}
