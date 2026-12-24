// CraftEditor - art batch import implementation.

#include "CraftArtImportCommandlet.h"
#include "CraftEditor.h"
#include "AssetImportTask.h"
#include "AssetToolsModule.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "Modules/ModuleManager.h"

namespace
{
	void AddTasks(const TCHAR* SubDir, const TCHAR* Pattern, const FString& DestinationPath, TArray<UAssetImportTask*>& OutTasks)
	{
		const FString Dir = FPaths::ConvertRelativePathToFull(FPaths::ProjectDir() / SubDir);
		TArray<FString> Files;
		IFileManager::Get().FindFiles(Files, *(Dir / Pattern), true, false);
		Files.Sort();
		for (const FString& Name : Files)
		{
			UAssetImportTask* Task = NewObject<UAssetImportTask>();
			Task->Filename = Dir / Name;
			Task->DestinationPath = DestinationPath;
			Task->bAutomated = true;
			Task->bReplaceExisting = true;
			Task->bSave = true;
			OutTasks.Add(Task);
			UE_LOG(LogCraftEditor, Display, TEXT("Queued %s -> %s"), *Task->Filename, *DestinationPath);
		}
	}
}

UCraftArtImportCommandlet::UCraftArtImportCommandlet()
{
	IsClient = false;
	IsServer = false;
	IsEditor = true;
	LogToConsole = true;
}

int32 UCraftArtImportCommandlet::Main(const FString& Params)
{
	TArray<UAssetImportTask*> Tasks;
	AddTasks(TEXT("Art/Export/Items"), TEXT("*.fbx"), TEXT("/Game/Art/Items"), Tasks);
	AddTasks(TEXT("Art/Export/Environment"), TEXT("*.fbx"), TEXT("/Game/Art/Environment"), Tasks);
	AddTasks(TEXT("Art/Export/Building"), TEXT("*.fbx"), TEXT("/Game/Art/Building"), Tasks);
	AddTasks(TEXT("Art/Export/Props"), TEXT("*.fbx"), TEXT("/Game/Art/Props"), Tasks);
	AddTasks(TEXT("Art/Export/Icons"), TEXT("*.png"), TEXT("/Game/Art/Icons"), Tasks);
	AddTasks(TEXT("Art/Export/UI"), TEXT("*.png"), TEXT("/Game/Art/UI"), Tasks);

	if (Tasks.Num() == 0)
	{
		UE_LOG(LogCraftEditor, Error, TEXT("Nothing to import under Art/Export."));
		return 1;
	}

	FAssetToolsModule& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools");
	AssetTools.Get().ImportAssetTasks(Tasks);
	UE_LOG(LogCraftEditor, Display, TEXT("ImportAssetTasks finished for %d files."), Tasks.Num());

	// Report what now exists under Content/Art.
	TArray<FString> Assets;
	IFileManager::Get().FindFilesRecursive(Assets, *(FPaths::ProjectContentDir() / TEXT("Art")), TEXT("*.uasset"), true, false, false);
	Assets.Sort();
	for (const FString& Asset : Assets)
	{
		UE_LOG(LogCraftEditor, Display, TEXT("Asset: %s"), *Asset);
	}
	UE_LOG(LogCraftEditor, Display, TEXT("Total assets under Content/Art: %d"), Assets.Num());
	return (Assets.Num() > 0) ? 0 : 1;
}
