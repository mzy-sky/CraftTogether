// CraftTests - contract tests for FCraftDeterministic (Craft.World.Deterministic).
// Golden vectors lock the algorithm: changing them changes every generated world (see CraftDeterministic.h).

#include "CraftDeterministic.h"
#include "Misc/AutomationTest.h"

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FCraftDeterministicTest, "Craft.World.Deterministic",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FCraftDeterministicTest::RunTest(const FString& Parameters)
{
	// --- Golden vectors (computed from the reference implementation) ---
	const uint64 KeyA = FCraftDeterministic::MakeKey(0xC0FFEE1234ULL, 2, FIntVector(3, -7, 11));
	TestTrue(TEXT("Golden key A (0xC0FFEE1234, layer 2, cell 3/-7/11)"), KeyA == 0x3531463f4e4f773cULL);
	TestTrue(TEXT("Golden u32 A salt 0"), FCraftDeterministic::HashToUInt32(KeyA, 0) == 1024682695u);
	TestTrue(TEXT("Golden u32 A salt 7"), FCraftDeterministic::HashToUInt32(KeyA, 7) == 2655732116u);
	TestTrue(TEXT("Golden unit float A salt 0"), FMath::Abs(FCraftDeterministic::HashToUnitFloat(KeyA, 0) - 0.238577485f) < 1e-7f);

	const uint64 KeyB = FCraftDeterministic::MakeKey(0x1ULL, 0, FIntVector(0, 0, 0));
	TestTrue(TEXT("Golden key B (seed 1, layer 0, origin)"), KeyB == 0xe28195ddd9ee4956ULL);
	TestTrue(TEXT("Golden u32 B salt 0"), FCraftDeterministic::HashToUInt32(KeyB, 0) == 881605914u);

	const uint64 KeyC = FCraftDeterministic::MakeKey(0xFFFFFFFFFFFFFFFFULL, 5, FIntVector(-1, -1, -1));
	TestTrue(TEXT("Golden key C (negative cell coordinates)"), KeyC == 0x02be794f798b7739ULL);
	TestTrue(TEXT("Golden u32 C salt 7"), FCraftDeterministic::HashToUInt32(KeyC, 7) == 1068701600u);

	// --- Properties ---
	// Same input => same output, independent of call order.
	TestTrue(TEXT("MakeKey is repeatable"), FCraftDeterministic::MakeKey(42ULL, 3, FIntVector(9, 9, 9)) == FCraftDeterministic::MakeKey(42ULL, 3, FIntVector(9, 9, 9)));

	// Different seed / layer / axis must produce different keys.
	TestTrue(TEXT("Seed changes key"), FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 2, 3)) != FCraftDeterministic::MakeKey(2ULL, 0, FIntVector(1, 2, 3)));
	TestTrue(TEXT("Layer changes key"), FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 2, 3)) != FCraftDeterministic::MakeKey(1ULL, 1, FIntVector(1, 2, 3)));
	TestTrue(TEXT("X changes key"), FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 2, 3)) != FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(2, 2, 3)));
	TestTrue(TEXT("Y changes key"), FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 2, 3)) != FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 3, 3)));
	TestTrue(TEXT("Z changes key"), FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 2, 3)) != FCraftDeterministic::MakeKey(1ULL, 0, FIntVector(1, 2, 4)));

	// Unit float stays inside [0, 1) for a spread of salts.
	bool bAllInRange = true;
	for (uint32 Salt = 0; Salt < 1024; ++Salt)
	{
		const float Value = FCraftDeterministic::HashToUnitFloat(KeyA, Salt);
		bAllInRange &= (Value >= 0.0f) && (Value < 1.0f);
	}
	TestTrue(TEXT("HashToUnitFloat stays in [0, 1)"), bAllInRange);

	return true;
}
