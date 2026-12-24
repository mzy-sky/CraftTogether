// CraftGameplay - interaction finder implementation.

#include "CraftInteractionComponent.h"
#include "CraftGameplay.h"
#include "Interactable.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/Actor.h"

UCraftInteractionComponent::UCraftInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	PrimaryComponentTick.TickInterval = 0.15f;
}

void UCraftInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
	RefreshCandidate();
}

void UCraftInteractionComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	RefreshCandidate();
}

void UCraftInteractionComponent::ClearTarget()
{
	CurrentTarget = nullptr;
	CurrentPrompt = FText::GetEmpty();
}

void UCraftInteractionComponent::RefreshCandidate()
{
	AActor* Owner = GetOwner();
	UWorld* World = GetWorld();
	if (Owner == nullptr || World == nullptr)
	{
		ClearTarget();
		return;
	}

	AActor* BestActor = nullptr;
	float BestDistSq = FMath::Square(InteractionRange);

	for (TActorIterator<AActor> It(World); It; ++It)
	{
		AActor* Candidate = *It;
		if (Candidate == nullptr || Candidate == Owner || !Candidate->Implements<UInteractable>())
		{
			continue;
		}

		const IInteractable* Interactable = Cast<IInteractable>(Candidate);
		if (Interactable == nullptr || !Interactable->CanInteract(Owner))
		{
			continue;
		}

		const float DistSq = FVector::DistSquared(Owner->GetActorLocation(), Candidate->GetActorLocation());
		if (DistSq <= BestDistSq)
		{
			BestDistSq = DistSq;
			BestActor = Candidate;
		}
	}

	if (BestActor == nullptr)
	{
		ClearTarget();
		return;
	}

	CurrentTarget = BestActor;
	const IInteractable* Interactable = Cast<IInteractable>(BestActor);
	const FText NewPrompt = (Interactable != nullptr) ? Interactable->GetInteractionPrompt(Owner) : FText::GetEmpty();
	if (!NewPrompt.EqualTo(CurrentPrompt))
	{
		CurrentPrompt = NewPrompt;
	}
}

bool UCraftInteractionComponent::TryInteract()
{
	AActor* Owner = GetOwner();
	if (Owner == nullptr)
	{
		return false;
	}

	if (!CurrentTarget.IsValid())
	{
		RefreshCandidate();
	}

	AActor* Target = CurrentTarget.Get();
	if (Target == nullptr)
	{
		return false;
	}

	IInteractable* Interactable = Cast<IInteractable>(Target);
	if (Interactable == nullptr)
	{
		ClearTarget();
		return false;
	}

	const bool bPerformed = Interactable->Interact(Owner);
	RefreshCandidate();
	return bPerformed;
}
