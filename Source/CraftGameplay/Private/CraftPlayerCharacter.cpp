// CraftGameplay - minimal third-person player character implementation.

#include "CraftPlayerCharacter.h"
#include "CraftGameplay.h"
#include "CraftInteractionComponent.h"
#include "CraftInventoryComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"

ACraftPlayerCharacter::ACraftPlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(34.0f, 88.0f);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 420.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	Inventory = CreateDefaultSubobject<UCraftInventoryComponent>(TEXT("Inventory"));
	Interaction = CreateDefaultSubobject<UCraftInteractionComponent>(TEXT("Interaction"));

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	if (UCharacterMovementComponent* Move = GetCharacterMovement())
	{
		Move->bOrientRotationToMovement = true;
		Move->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
		Move->MaxWalkSpeed = 420.0f;
	}
}

void ACraftPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	if (PlayerInputComponent == nullptr)
	{
		return;
	}

	// Prototype-only bindings (legacy keys): to be replaced by EnhancedInput assets once input assets exist.
	PlayerInputComponent->BindAxisKey(EKeys::W, this, &ACraftPlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxisKey(EKeys::S, this, &ACraftPlayerCharacter::MoveBackward);
	PlayerInputComponent->BindAxisKey(EKeys::D, this, &ACraftPlayerCharacter::MoveRight);
	PlayerInputComponent->BindAxisKey(EKeys::A, this, &ACraftPlayerCharacter::MoveLeft);
	PlayerInputComponent->BindAxisKey(EKeys::MouseX, this, &ACraftPlayerCharacter::Turn);
	PlayerInputComponent->BindAxisKey(EKeys::MouseY, this, &ACraftPlayerCharacter::LookUp);
	PlayerInputComponent->BindKey(EKeys::E, IE_Pressed, this, &ACraftPlayerCharacter::OnInteractPressed);
}

void ACraftPlayerCharacter::MoveForward(float Value)
{
	if (Controller != nullptr && Value != 0.0f)
	{
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Value);
	}
}

void ACraftPlayerCharacter::MoveBackward(float Value)
{
	MoveForward(-Value);
}

void ACraftPlayerCharacter::MoveRight(float Value)
{
	if (Controller != nullptr && Value != 0.0f)
	{
		const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Value);
	}
}

void ACraftPlayerCharacter::MoveLeft(float Value)
{
	MoveRight(-Value);
}

void ACraftPlayerCharacter::Turn(float Value)
{
	AddControllerYawInput(Value);
}

void ACraftPlayerCharacter::LookUp(float Value)
{
	AddControllerPitchInput(Value);
}

void ACraftPlayerCharacter::OnInteractPressed()
{
	if (Interaction == nullptr)
	{
		return;
	}

	const bool bPerformed = Interaction->TryInteract();
	UE_LOG(LogCraftGameplay, Log, TEXT("Interact pressed -> %s (target: %s)"),
		bPerformed ? TEXT("performed") : TEXT("none/failed"),
		*GetNameSafe(Interaction->GetCurrentTarget()));
}
