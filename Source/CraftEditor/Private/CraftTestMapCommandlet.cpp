// CraftEditor - M1 test level generator implementation.

#include "CraftTestMapCommandlet.h"
#include "CraftEditor.h"
#include "CraftGatherNode.h"
#include "Components/LightComponent.h"
#include "Components/SkyAtmosphereComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyLight.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/World.h"
#include "FileHelpers.h"
#include "GameFramework/PlayerStart.h"
#include "HAL/FileManager.h"
#include "Misc/PackageName.h"

namespace
{
	const TCHAR* const TestMapPackage = TEXT("/Game/Maps/L_TestScene");

	/** 一个静态网格的摆放记录 (cm, 角度)。 */
	struct FMeshPlacement
	{
		const TCHAR* Mesh;
		float X;
		float Y;
		float Z;
		float Yaw;
		float Scale;
	};

	UStaticMesh* LoadCraftMesh(const TCHAR* Path)
	{
		UStaticMesh* Mesh = LoadObject<UStaticMesh>(nullptr, Path);
		if (Mesh == nullptr)
		{
			UE_LOG(LogCraftEditor, Warning, TEXT("TestMap: mesh not found: %s"), Path);
		}
		return Mesh;
	}

	AStaticMeshActor* SpawnMesh(UWorld* World, const TCHAR* MeshPath, const FVector& Location, float Yaw, float Scale)
	{
		UStaticMesh* Mesh = LoadCraftMesh(MeshPath);
		if (Mesh == nullptr || World == nullptr)
		{
			return nullptr;
		}
		AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(Location, FRotator(0.f, Yaw, 0.f));
		if (Actor == nullptr)
		{
			return nullptr;
		}
		Actor->GetStaticMeshComponent()->SetStaticMesh(Mesh);
		Actor->SetActorScale3D(FVector(Scale));
		return Actor;
	}

	bool SpawnGatherNode(UWorld* World, const TCHAR* MeshPath, const FVector& Location, const TCHAR* ItemId, const FText& DisplayName, int32 Charges)
	{
		if (World == nullptr)
		{
			return false;
		}
		ACraftGatherNode* Node = World->SpawnActor<ACraftGatherNode>(Location, FRotator::ZeroRotator);
		if (Node == nullptr)
		{
			return false;
		}

		Node->ResourceItemId = FName(ItemId);
		Node->DisplayName = DisplayName;
		Node->RemainingCharges = Charges;
		Node->YieldPerGather = 1;

		// 构造函数的引擎 Cube 占位网格换成对应的 SM_ 资产 (编辑器期覆盖, 保存进地图)。
		if (UStaticMesh* Mesh = LoadCraftMesh(MeshPath))
		{
			if (UStaticMeshComponent* MeshComponent = Node->FindComponentByClass<UStaticMeshComponent>())
			{
				MeshComponent->SetStaticMesh(Mesh);
			}
		}
		return true;
	}

	// 采集节点: 出生点周围一圈 (半径 3-6 m), 每个物品一个。
	struct FGatherPlacement
	{
		const TCHAR* Mesh;
		float X;
		float Y;
		const TCHAR* ItemId;
		const FText* Name;
		int32 Charges;
	};
}

UCraftTestMapCommandlet::UCraftTestMapCommandlet()
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

int32 UCraftTestMapCommandlet::Main(const FString& Params)
{
	UWorld* World = UEditorLoadingAndSavingUtils::NewBlankMap(false);
	if (World == nullptr)
	{
		UE_LOG(LogCraftEditor, Error, TEXT("TestMap: could not create a blank map."));
		return 1;
	}

	// ---------- 光照 / 天空: 全动态 (r.AllowStaticLighting=False), 无需烘焙 ----------
	if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(FVector(0.f, 0.f, 500.f), FRotator(-42.f, 55.f, 0.f)))
	{
		if (ULightComponent* SunComponent = Sun->GetLightComponent())
		{
			SunComponent->SetMobility(EComponentMobility::Movable);
			SunComponent->SetIntensity(3.0f);
			SunComponent->SetLightColor(FLinearColor(1.0f, 0.94f, 0.85f), false);
		}
	}
	World->SpawnActor<ASkyAtmosphere>(FVector::ZeroVector, FRotator::ZeroRotator);
	if (ASkyLight* SkyActor = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator))
	{
		if (USkyLightComponent* SkyComponent = SkyActor->GetLightComponent())
		{
			SkyComponent->SetMobility(EComponentMobility::Movable);
			SkyComponent->bRealTimeCapture = true;
			SkyComponent->SetIntensity(1.0f);
		}
	}
	World->SpawnActor<AExponentialHeightFog>(FVector(0.f, 0.f, 100.f), FRotator::ZeroRotator);

	// ---------- 地面: 40m x 40m 平板, 顶面在 Z=0 (引擎 Cube 占位; Fab 地面到位后替换) ----------
	if (UStaticMesh* CubeMesh = LoadCraftMesh(TEXT("/Engine/BasicShapes/Cube.Cube")))
	{
		if (AStaticMeshActor* Ground = World->SpawnActor<AStaticMeshActor>(FVector(0.f, 0.f, -20.f), FRotator::ZeroRotator))
		{
			Ground->GetStaticMeshComponent()->SetStaticMesh(CubeMesh);
			Ground->SetActorScale3D(FVector(40.f, 40.f, 0.4f));
		}
	}

	// ---------- 玩家出生点 ----------
	World->SpawnActor<APlayerStart>(FVector(0.f, 0.f, 100.f), FRotator::ZeroRotator);

	// ---------- 采集节点 ----------
	const FText BranchName = NSLOCTEXT("Craft", "TestMap.Branch", "树枝");
	const FText StoneName = NSLOCTEXT("Craft", "TestMap.Stone", "石块");
	const FText OreName = NSLOCTEXT("Craft", "TestMap.Ore", "铁矿石");
	const FText HerbName = NSLOCTEXT("Craft", "TestMap.Herb", "灵草");
	const FText PlankName = NSLOCTEXT("Craft", "TestMap.Plank", "木板");

	const FGatherPlacement GatherNodes[] =
	{
		{ TEXT("/Game/Art/Items/SM_BranchPile_01.SM_BranchPile_01"), 320.f, 160.f, TEXT("Item.Raw.Branch"), &BranchName, 4 },
		{ TEXT("/Game/Art/Items/SM_Stone_01.SM_Stone_01"), 320.f, -160.f, TEXT("Item.Raw.Stone"), &StoneName, 4 },
		{ TEXT("/Game/Art/Items/SM_Ore_Iron_01.SM_Ore_Iron_01"), 560.f, 0.f, TEXT("Item.Raw.IronOre"), &OreName, 3 },
		{ TEXT("/Game/Art/Items/SM_Herb_Spirit_01.SM_Herb_Spirit_01"), -320.f, 180.f, TEXT("Item.Raw.Herb"), &HerbName, 4 },
		{ TEXT("/Game/Art/Items/SM_Plank_01.SM_Plank_01"), -320.f, -180.f, TEXT("Item.Crafted.Plank"), &PlankName, 3 },
		{ TEXT("/Game/Art/Items/SM_BranchPile_01.SM_BranchPile_01"), 0.f, -520.f, TEXT("Item.Raw.Branch"), &BranchName, 5 },
	};
	for (const FGatherPlacement& G : GatherNodes)
	{
		SpawnGatherNode(World, G.Mesh, FVector(G.X, G.Y, 0.f), G.ItemId, *G.Name, G.Charges);
	}

	// ---------- 陈设: 营地 (北) / 围栏 / 小径 / 建筑样例 (东南) / 植被与岩石 (外围) ----------
	const FMeshPlacement Decorations[] =
	{
		// 营地
		{ TEXT("/Game/Art/Props/SM_Campfire_01.SM_Campfire_01"), 0.f, 620.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Workbench_01.SM_Workbench_01"), 240.f, 720.f, 0.f, 200.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Chest_01.SM_Chest_01"), -230.f, 720.f, 0.f, 15.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Stove_Furnace_01.SM_Stove_Furnace_01"), 440.f, 640.f, 0.f, -90.f, 1.f },
		{ TEXT("/Game/Art/Props/SM_Stone_Lantern_01.SM_Stone_Lantern_01"), 170.f, 560.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Props/SM_Stone_Lantern_01.SM_Stone_Lantern_01"), -170.f, 560.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Props/SM_Tool_Axe_01.SM_Tool_Axe_01"), 250.f, 690.f, 0.f, 30.f, 1.f },
		{ TEXT("/Game/Art/Props/SM_Tool_Pickaxe_01.SM_Tool_Pickaxe_01"), 230.f, 750.f, 0.f, -20.f, 1.f },
		{ TEXT("/Game/Art/Props/SM_Charm_Talisman_01.SM_Charm_Talisman_01"), -230.f, 750.f, 0.f, 10.f, 1.f },
		{ TEXT("/Game/Art/Props/SM_Pill_Bottle_01.SM_Pill_Bottle_01"), -180.f, 700.f, 0.f, 0.f, 1.f },

		// 围栏 (营地北缘)
		{ TEXT("/Game/Art/Building/SM_Fence_01.SM_Fence_01"), -200.f, 920.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Fence_01.SM_Fence_01"), 0.f, 920.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Fence_01.SM_Fence_01"), 200.f, 920.f, 0.f, 0.f, 1.f },

		// 石板小径 (出生点 -> 营地)
		{ TEXT("/Game/Art/Building/SM_Floor_Tile_01.SM_Floor_Tile_01"), 0.f, 120.f, 1.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Floor_Tile_01.SM_Floor_Tile_01"), 0.f, 320.f, 1.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Floor_Tile_01.SM_Floor_Tile_01"), 0.f, 520.f, 1.f, 0.f, 1.f },

		// 建筑样例 (东南角): 白墙 + 窗墙 + 木柱
		{ TEXT("/Game/Art/Building/SM_Wall_Plain_01.SM_Wall_Plain_01"), 700.f, -780.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Wall_Window_01.SM_Wall_Window_01"), 900.f, -780.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Pillar_Wood_01.SM_Pillar_Wood_01"), 600.f, -780.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Building/SM_Pillar_Wood_01.SM_Pillar_Wood_01"), 1000.f, -780.f, 0.f, 0.f, 1.f },

		// 树木 / 竹
		{ TEXT("/Game/Art/Environment/SM_Tree_Pine_01.SM_Tree_Pine_01"), 700.f, 980.f, 0.f, 20.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Tree_Pine_01.SM_Tree_Pine_01"), -760.f, 900.f, 0.f, 140.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Tree_Broadleaf_01.SM_Tree_Broadleaf_01"), 980.f, -520.f, 0.f, 70.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Tree_Broadleaf_01.SM_Tree_Broadleaf_01"), -880.f, -640.f, 0.f, 210.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Bamboo_Cluster_01.SM_Bamboo_Cluster_01"), 960.f, 180.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Bamboo_Cluster_01.SM_Bamboo_Cluster_01"), -980.f, 240.f, 0.f, 60.f, 1.f },

		// 灌木 / 草丛
		{ TEXT("/Game/Art/Environment/SM_Bush_01.SM_Bush_01"), 520.f, 520.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Bush_01.SM_Bush_01"), -520.f, 520.f, 0.f, 80.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Bush_01.SM_Bush_01"), 620.f, -420.f, 0.f, 160.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Grass_Tuft_01.SM_Grass_Tuft_01"), 420.f, 380.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Grass_Tuft_01.SM_Grass_Tuft_01"), -420.f, 380.f, 0.f, 40.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Grass_Tuft_01.SM_Grass_Tuft_01"), 500.f, -330.f, 0.f, 90.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Grass_Tuft_01.SM_Grass_Tuft_01"), -480.f, -420.f, 0.f, 120.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Grass_Tuft_01.SM_Grass_Tuft_01"), 760.f, 120.f, 0.f, 200.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Grass_Tuft_01.SM_Grass_Tuft_01"), -760.f, -160.f, 0.f, 300.f, 1.f },

		// 岩石 / 树桩 / 倒木 / 蘑菇
		{ TEXT("/Game/Art/Environment/SM_Rock_Boulder_01.SM_Rock_Boulder_01"), 860.f, -220.f, 0.f, 30.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Rock_Boulder_01.SM_Rock_Boulder_01"), -780.f, -80.f, 0.f, 110.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Rock_Flat_01.SM_Rock_Flat_01"), 660.f, 200.f, 0.f, 45.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Rock_Flat_01.SM_Rock_Flat_01"), -660.f, -460.f, 0.f, 15.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Stump_01.SM_Stump_01"), 480.f, 800.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Log_01.SM_Log_01"), -520.f, 880.f, 0.f, 25.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Mushroom_01.SM_Mushroom_01"), 720.f, 800.f, 0.f, 0.f, 1.f },
		{ TEXT("/Game/Art/Environment/SM_Mushroom_01.SM_Mushroom_01"), -700.f, 780.f, 0.f, 40.f, 1.f },
	};
	for (const FMeshPlacement& D : Decorations)
	{
		SpawnMesh(World, D.Mesh, FVector(D.X, D.Y, D.Z), D.Yaw, D.Scale);
	}

	// ---------- 保存 ----------
	const FString Filename = FPackageName::LongPackageNameToFilename(TestMapPackage, FPackageName::GetMapPackageExtension());
	IFileManager::Get().Delete(*Filename, false, true, true);
	const bool bSaved = UEditorLoadingAndSavingUtils::SaveMap(World, TestMapPackage);
	UE_LOG(LogCraftEditor, Display, TEXT("TestMap: saved %s -> %s (%d gather nodes, %d decorations) : %s"),
		TestMapPackage, *Filename, static_cast<int32>(UE_ARRAY_COUNT(GatherNodes)), static_cast<int32>(UE_ARRAY_COUNT(Decorations)), bSaved ? TEXT("OK") : TEXT("FAILED"));
	return bSaved ? 0 : 1;
}
