// Copyright Epic Games, Inc. All Rights Reserved.

#include "ExperienceGem.h"

#include "AntonioCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Kismet/GameplayStatics.h"
#include "SurvivalLevelComponent.h"
#include "UObject/ConstructorHelpers.h"

AExperienceGem::AExperienceGem()
{
	PrimaryActorTick.bCanEverTick = true;

	PickupSphere = CreateDefaultSubobject<USphereComponent>(TEXT("PickupSphere"));
	SetRootComponent(PickupSphere);
	PickupSphere->InitSphereRadius(18.0f);
	PickupSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PickupSphere->SetCollisionResponseToAllChannels(ECR_Overlap);
	PickupSphere->SetGenerateOverlapEvents(true);

	ProxyBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProxyBody"));
	ProxyBody->SetupAttachment(RootComponent);
	ProxyBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProxyBody->SetRelativeScale3D(FVector(0.18f, 0.18f, 0.18f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> GemMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
	if (GemMesh.Succeeded())
	{
		ProxyBody->SetStaticMesh(GemMesh.Object);
	}
}

void AExperienceGem::BeginPlay()
{
	Super::BeginPlay();

	UpdateTargetPlayer();
	FVector Location = GetActorLocation();
	Location.Z = FixedZ;
	SetActorLocation(Location);
}

void AExperienceGem::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!TargetPlayer || TargetPlayer->IsPendingKillPending())
	{
		UpdateTargetPlayer();
	}

	if (!TargetPlayer)
	{
		return;
	}

	const FVector Current = GetActorLocation();
	const FVector PlayerLocation = TargetPlayer->GetActorLocation();
	const float Distance2D = FVector::Dist2D(Current, PlayerLocation);

	if (Distance2D <= PickupRadius)
	{
		TryCollect();
		return;
	}

	if (Distance2D <= MagnetRadius)
	{
		FVector Direction = PlayerLocation - Current;
		Direction.Z = 0.0f;
		if (!Direction.IsNearlyZero())
		{
			FVector NextLocation = Current + Direction.GetSafeNormal() * MagnetSpeed * DeltaSeconds;
			NextLocation.Z = FixedZ;
			SetActorLocation(NextLocation, false, nullptr, ETeleportType::TeleportPhysics);
		}
	}
}

void AExperienceGem::SetExpValue(int32 NewExpValue)
{
	ExpValue = FMath::Max(1, NewExpValue);
}

void AExperienceGem::UpdateTargetPlayer()
{
	TargetPlayer = Cast<AAntonioCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
}

void AExperienceGem::TryCollect()
{
	if (!TargetPlayer)
	{
		return;
	}

	if (USurvivalLevelComponent* LevelComponent = TargetPlayer->GetLevelComponent())
	{
		LevelComponent->AddExp(ExpValue);
	}

	Destroy();
}
