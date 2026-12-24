// CraftEditor - bootstrap data table generator implementation.

#include "CraftDataBootstrapCommandlet.h"
#include "CraftEditor.h"
#include "CraftItemDefinition.h"
#include "CraftRecipeDefinition.h"
#include "Engine/DataTable.h"
#include "GameplayTagContainer.h"
#include "HAL/FileManager.h"
#include "Misc/PackageName.h"
#include "UObject/Package.h"
#include "UObject/SavePackage.h"

namespace
{
	const TCHAR* const ItemTablePackage = TEXT("/Game/Data/DT_Item_Base");
	const TCHAR* const RecipeTablePackage = TEXT("/Game/Data/DT_Recipe_Base");

	/** Build (and save) one DataTable asset. Returns true on success. */
	template <typename RowT>
	bool SaveTable(const TCHAR* PackageName, const TCHAR* AssetName, const TArray<TPair<FName, RowT>>& Rows)
	{
		UPackage* Package = CreatePackage(PackageName);
		if (Package == nullptr)
		{
			UE_LOG(LogCraftEditor, Error, TEXT("Could not create package %s"), PackageName);
			return false;
		}

		UDataTable* Table = NewObject<UDataTable>(Package, FName(AssetName), RF_Public | RF_Standalone);
		if (Table == nullptr)
		{
			UE_LOG(LogCraftEditor, Error, TEXT("Could not create DataTable %s"), AssetName);
			return false;
		}

		Table->RowStruct = RowT::StaticStruct();
		for (const TPair<FName, RowT>& Pair : Rows)
		{
			Table->AddRow(Pair.Key, Pair.Value);
		}

		Table->MarkPackageDirty();
		const FString Filename = FPackageName::LongPackageNameToFilename(PackageName, FPackageName::GetAssetPackageExtension());
		// Re-runs: remove the previous asset file so SavePackage can write a fresh one.
		IFileManager::Get().Delete(*Filename, false, true, true);
		FSavePackageArgs SaveArgs;
		SaveArgs.TopLevelFlags = RF_Public | RF_Standalone;
		SaveArgs.SaveFlags = SAVE_NoError;
		const bool bSaved = UPackage::SavePackage(Package, Table, *Filename, SaveArgs);
		UE_LOG(LogCraftEditor, Display, TEXT("Saved %s (%d rows) -> %s : %s"),
			AssetName, Rows.Num(), *Filename, bSaved ? TEXT("OK") : TEXT("FAILED"));
		return bSaved;
	}

	FGameplayTag OptionalTag(const TCHAR* Name)
	{
		return FGameplayTag::RequestGameplayTag(FName(Name), false);
	}
}

UCraftDataBootstrapCommandlet::UCraftDataBootstrapCommandlet()
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

int32 UCraftDataBootstrapCommandlet::Main(const FString& Params)
{
	// ---------- Items ----------
	// RowName is the item DefID; keep it stable forever (saves reference it).
	TArray<TPair<FName, FCraftItemDefRow>> Items;

	auto AddItem = [&Items](const TCHAR* Id, const FText& Name, int32 MaxStack, const TCHAR* Category)
	{
		FCraftItemDefRow Row;
		Row.DisplayName = Name;
		Row.MaxStack = MaxStack;
		Row.Category = OptionalTag(Category);
		Items.Emplace(FName(Id), Row);
	};

	AddItem(TEXT("Item.Raw.Branch"), NSLOCTEXT("Craft", "Item.Raw.Branch", "树枝"), 99, TEXT("Craft.Item.Material"));
	AddItem(TEXT("Item.Raw.Stone"), NSLOCTEXT("Craft", "Item.Raw.Stone", "石块"), 99, TEXT("Craft.Item.Material"));
	AddItem(TEXT("Item.Raw.IronOre"), NSLOCTEXT("Craft", "Item.Raw.IronOre", "铁矿石"), 99, TEXT("Craft.Item.Material"));
	AddItem(TEXT("Item.Raw.Herb"), NSLOCTEXT("Craft", "Item.Raw.Herb", "灵草"), 99, TEXT("Craft.Item.Material"));
	AddItem(TEXT("Item.Crafted.Plank"), NSLOCTEXT("Craft", "Item.Crafted.Plank", "木板"), 99, TEXT("Craft.Item.Crafted"));

	// ---------- Recipes ----------
	TArray<TPair<FName, FCraftRecipeRow>> Recipes;

	{
		// 4 branches + 2 stones -> 2 planks
		FCraftRecipeRow Row;
		Row.Inputs = { FCraftIngredient(TEXT("Item.Raw.Branch"), 4), FCraftIngredient(TEXT("Item.Raw.Stone"), 2) };
		Row.Outputs = { FCraftItemStack(TEXT("Item.Crafted.Plank"), 2) };
		Row.CraftSeconds = 1.5f;
		Recipes.Emplace(FName(TEXT("Recipe.Assemble.Plank")), Row);
	}

	const bool bItemsOk = SaveTable<FCraftItemDefRow>(ItemTablePackage, TEXT("DT_Item_Base"), Items);
	const bool bRecipesOk = SaveTable<FCraftRecipeRow>(RecipeTablePackage, TEXT("DT_Recipe_Base"), Recipes);
	return (bItemsOk && bRecipesOk) ? 0 : 1;
}
