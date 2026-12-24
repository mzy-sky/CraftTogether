// CraftWorld - deterministic hashing used by every generation layer (L0-L3).
// Contract: the same (WorldSeed, Layer, Cell) always yields the same numbers on every platform and run.
// No engine RNG, no global state, no time-based input.

#pragma once

#include "CoreMinimal.h"

/**
 * FCraftDeterministic
 * 职责: 世界生成的确定性数值源; 所有分层生成只允许从这里取随机性。
 * 生命周期: 纯静态函数, 无状态。
 * 数据来源: WorldSeed (存档) + 层级编号 + 整数格坐标。
 * 修改注意: Mix / MakeKey 的输出是生成结果的“身份”, 改动会改变所有已生成世界;
 *           如需换算法必须提升世界生成版本号并在存档层做迁移, 不要静默替换。
 */
struct CRAFTWORLD_API FCraftDeterministic
{
	/** splitmix64 finalizer: strong 64-bit avalanche, stateless. */
	static uint64 Mix(uint64 Value);

	/** Build the per-cell key from the world seed, generation layer id and integer cell coordinate. */
	static uint64 MakeKey(uint64 WorldSeed, int32 Layer, const FIntVector& Cell);

	/** Derive a 32-bit value from a cell key. Salt separates independent streams of the same cell. */
	static uint32 HashToUInt32(uint64 Key, uint32 Salt = 0);

	/** Derive a float in [0, 1) with a resolution of 2^-24. */
	static float HashToUnitFloat(uint64 Key, uint32 Salt = 0);
};
