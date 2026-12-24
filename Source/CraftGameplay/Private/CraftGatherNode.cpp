// CraftGameplay - gatherable resource node implementation.

#include "CraftGatherNode.h"
#include "CraftGameplay.h"
#include "CraftInventoryComponent.h"
#include "CraftItemTypes.h"
#include "CraftEvent.h"
#include "CraftEventBus.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
	FGameplayTag MakeTag(const TCHAR* Name)
	{
		return FGameplayTag::RequestGameplayTag(FName(Name), false);
	}

	const FGameplayTag& GatheredTag()
	{
		static const FGameplayTag Tag = MakeTag(TEXT("Craft.Resource.Gathered"));
		return Tag;
	}

	const FGameplayTag& InteractionPerformedTag()
	{
		static const FGameplayTag Tag = MakeTag(TEXT("Craft.Interaction.Performed"));
		return Tag;
	}
}

ACraftGatherNode::ACraftGatherNode()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	MeshComponent->SetupAttachment(RootComponent);

	DisplayName = NSLOCTEXT("Craft", "GatherNode.DefaultName", "资源");

	// Development placeholder visual: engine basic cube (1 m). Replace with an original Blender SM_ asset later.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> PlaceholderMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (PlaceholderMesh.Succeeded())
	{
		MeshComponent->SetStaticMesh(PlaceholderMesh.Object);
	}
}

FText ACraftGatherNode::GetInteractionPrompt(const AActor* Interactor) const
{
	if (IsDepleted())
	{
		return FText::GetEmpty();
	}
	return FText::Format(NSLOCTEXT("Craft", "GatherNode.PromptFormat", "采集 {0}"), DisplayName);
}

bool ACraftGatherNode::CanInteract(const AActor* Interactor) const
{
	return !IsDepleted();
}

bool ACraftGatherNode::Interact(AActor* Interactor)
{
	if (IsDepleted() || Interactor == nullptr)
	{
		return false;
	}

	UCraftInventoryComponent* Inventory = Interactor->FindComponentByClass<UCraftInventoryComponent>();
	if (Inventory == nullptr)
	{
		UE_LOG(LogCraftGameplay, Verbose, TEXT("Gather node '%s': interactor has no inventory component."), *GetNameSafe(Interactor));
		return false;
	}

	FCraftItemStack Request(ResourceItemId, FMath::Min(FMath::Max(1, YieldPerGather), RemainingCharges));
	const int32 Added = Inventory->AddItem(Request, true);
	if (Added <= 0)
	{
		UE_LOG(LogCraftGameplay, Verbose, TEXT("Gather node '%s': inventory could not accept '%s'."), *GetName(), *ResourceItemId.ToString());
		return false;
	}

	RemainingCharges -= Added;
	if (IsDepleted() && MeshComponent != nullptr)
	{
		MeshComponent->SetVisibility(false);
	}

	if (UCraftEventBus* Bus = UCraftEventBus::Get(this))
	{
		FCraftEvent Gathered(GatheredTag());
		Gathered.Source = this;
		Gathered.Target = Interactor;
		Gathered.Amount = Added;
		Gathered.Location = GetActorLocation();
		Bus->Publish(Gathered);

		FCraftEvent Performed(InteractionPerformedTag());
		Performed.Source = this;
		Performed.Target = Interactor;
		Performed.Amount = Added;
		Performed.Location = GetActorLocation();
		Bus->Publish(Performed);
	}

	UE_LOG(LogCraftGameplay, Log, TEXT("Gathered %d x '%s' from '%s' (%d left)."), Added, *ResourceItemId.ToString(), *GetName(), RemainingCharges);
	return true;
}
