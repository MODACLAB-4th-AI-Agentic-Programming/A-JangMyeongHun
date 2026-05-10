// Copyright Epic Games, Inc. All Rights Reserved.

#include "AntonioCharacter.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "SurvivalLevelComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "WeaponManagerComponent.h"

BEGIN_FUNCTION_BUILD_OPTIMIZATION

AAntonioCharacter::AAntonioCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AutoPossessPlayer = EAutoReceiveInput::Player0;

	GetCapsuleComponent()->InitCapsuleSize(42.0f, 88.0f);

	UCharacterMovementComponent* MoveComp = GetCharacterMovement();
	MoveComp->MaxWalkSpeed = MoveSpeed;
	MoveComp->MaxFlySpeed = MoveSpeed;
	MoveComp->DefaultLandMovementMode = MOVE_Flying;
	MoveComp->DefaultWaterMovementMode = MOVE_Flying;
	MoveComp->GravityScale = 0.0f;
	MoveComp->BrakingDecelerationFlying = 4096.0f;
	MoveComp->bOrientRotationToMovement = false;
	MoveComp->bConstrainToPlane = true;
	MoveComp->SetPlaneConstraintNormal(FVector::UpVector);
	MoveComp->bSnapToPlaneAtStart = true;
	MoveComp->RotationRate = FRotator(0.0f, 720.0f, 0.0f);

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 1200.0f;
	CameraBoom->SetRelativeRotation(FRotator(-90.0f, 0.0f, 0.0f));
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->bInheritPitch = false;
	CameraBoom->bInheritYaw = false;
	CameraBoom->bInheritRoll = false;
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->bUsePawnControlRotation = false;

	TopDownCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCamera->bUsePawnControlRotation = false;
	TopDownCamera->ProjectionMode = ECameraProjectionMode::Orthographic;
	TopDownCamera->OrthoWidth = 1600.0f;

	ProxyBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProxyBody"));
	ProxyBody->SetupAttachment(RootComponent);
	ProxyBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProxyBody->SetRelativeLocation(FVector(0.0f, 0.0f, -18.0f));
	ProxyBody->SetRelativeScale3D(FVector(0.8f, 0.8f, 1.15f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		ProxyBody->SetStaticMesh(CylinderMesh.Object);
	}

	WeaponManager = CreateDefaultSubobject<UWeaponManagerComponent>(TEXT("WeaponManager"));
	LevelComponent = CreateDefaultSubobject<USurvivalLevelComponent>(TEXT("LevelComponent"));
}

void AAntonioCharacter::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
}

void AAntonioCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
	GetCharacterMovement()->MaxFlySpeed = MoveSpeed;

	const FVector MoveInput = ReadKeyboardMoveInput();
	if (!MoveInput.IsNearlyZero())
	{
		LastMoveDirection = MoveInput.GetSafeNormal();
		const FVector DirectStep = LastMoveDirection * MoveSpeed * DeltaSeconds;
		const FVector BeforeLocation = GetActorLocation();
		FVector TargetLocation = BeforeLocation + DirectStep;
		TargetLocation.Z = BeforeLocation.Z;
		const bool bMoved = SetActorLocation(TargetLocation, false, nullptr, ETeleportType::TeleportPhysics);

		const FRotator FacingRotation = LastMoveDirection.Rotation();
		SetActorRotation(FRotator(0.0f, FacingRotation.Yaw, 0.0f));

		(void)bMoved;
	}
}

void AAntonioCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AAntonioCharacter::ApplySurvivalDamage(float Amount)
{
	if (Amount <= 0.0f)
	{
		return;
	}

	Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);
}

void AAntonioCharacter::Heal(float Amount)
{
	if (Amount <= 0.0f)
	{
		return;
	}

	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
}

float AAntonioCharacter::GetHealthRatio() const
{
	return MaxHealth > 0.0f ? Health / MaxHealth : 0.0f;
}

FVector AAntonioCharacter::ReadKeyboardMoveInput() const
{
	const APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return FVector::ZeroVector;
	}

	float Vertical = 0.0f;
	float Horizontal = 0.0f;

	if (PC->IsInputKeyDown(EKeys::W) || PC->IsInputKeyDown(EKeys::Up))
	{
		Vertical += 1.0f;
	}
	if (PC->IsInputKeyDown(EKeys::S) || PC->IsInputKeyDown(EKeys::Down))
	{
		Vertical -= 1.0f;
	}
	if (PC->IsInputKeyDown(EKeys::D) || PC->IsInputKeyDown(EKeys::Right))
	{
		Horizontal += 1.0f;
	}
	if (PC->IsInputKeyDown(EKeys::A) || PC->IsInputKeyDown(EKeys::Left))
	{
		Horizontal -= 1.0f;
	}

	FVector ScreenUp = FVector::ForwardVector;
	FVector ScreenRight = FVector::RightVector;

	if (TopDownCamera)
	{
		ScreenUp = TopDownCamera->GetUpVector();
		ScreenRight = TopDownCamera->GetRightVector();
	}

	ScreenUp.Z = 0.0f;
	ScreenRight.Z = 0.0f;

	if (!ScreenUp.Normalize())
	{
		ScreenUp = FVector::ForwardVector;
	}
	if (!ScreenRight.Normalize())
	{
		ScreenRight = FVector::RightVector;
	}

	const FVector TempVector = (ScreenUp * Vertical + ScreenRight * Horizontal).GetClampedToMaxSize(1.0f);

	return TempVector;
}

END_FUNCTION_BUILD_OPTIMIZATION
