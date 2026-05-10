// Copyright Epic Games, Inc. All Rights Reserved.

#include "EnemyBase.h"

#include "AntonioCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "ExperienceGem.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AEnemyBase::AEnemyBase()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	SetRootComponent(CollisionSphere);
	CollisionSphere->InitSphereRadius(34.0f);
	CollisionSphere->SetCollisionProfileName(TEXT("Pawn"));
	CollisionSphere->SetGenerateOverlapEvents(true);

	ProxyBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProxyBody"));
	ProxyBody->SetupAttachment(RootComponent);
	ProxyBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProxyBody->SetRelativeScale3D(FVector(0.7f, 0.7f, 0.9f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		ProxyBody->SetStaticMesh(SphereMesh.Object);
	}
}

void AEnemyBase::BeginPlay()
{
	Super::BeginPlay();

	ApplyTypeStats(0.0f);
	UpdateTargetPlayer();

	FVector Location = GetActorLocation();
	Location.Z = FixedZ;
	SetActorLocation(Location);
}

void AEnemyBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bDead)
	{
		return;
	}

	HitFlashTimer = FMath::Max(0.0f, HitFlashTimer - DeltaSeconds);

	if (!TargetPlayer || TargetPlayer->IsPendingKillPending())
	{
		UpdateTargetPlayer();
	}

	MoveTowardPlayer(DeltaSeconds);

	if (TargetPlayer && FVector::Dist2D(GetActorLocation(), TargetPlayer->GetActorLocation()) <= CollisionSphere->GetScaledSphereRadius() + 42.0f)
	{
		TargetPlayer->ApplySurvivalDamage(TouchDamagePerSecond * DeltaSeconds);
	}
}

void AEnemyBase::InitializeEnemy(ESurvivalEnemyType NewEnemyType, float ElapsedTime, bool bAsBoss)
{
	EnemyType = NewEnemyType;
	bBoss = bAsBoss;
	bDead = false;
	ApplyTypeStats(ElapsedTime);
}

void AEnemyBase::ApplyEnemyDamage(float Amount)
{
	if (bDead || Amount <= 0.0f)
	{
		return;
	}

	Health = FMath::Clamp(Health - Amount, 0.0f, MaxHealth);
	HitFlashTimer = 0.08f;

	if (Health <= 0.0f)
	{
		Die();
	}
}

void AEnemyBase::Die()
{
	if (bDead)
	{
		return;
	}

	bDead = true;
	DropExperienceGem();
	OnEnemyDied.Broadcast(this);
	Destroy();
}

float AEnemyBase::GetHealthRatio() const
{
	return MaxHealth > 0.0f ? Health / MaxHealth : 0.0f;
}

void AEnemyBase::ApplyTypeStats(float ElapsedTime)
{
	float BaseHealth = 10.0f;
	float TypeSpeedBonus = 0.0f;
	ExpValue = 1;
	VisualScale = 1.0f;

	if (EnemyType == ESurvivalEnemyType::Bat)
	{
		BaseHealth = 8.0f;
		TypeSpeedBonus = 95.0f;
		ExpValue = 2;
		VisualScale = 0.9f;
	}
	else if (EnemyType == ESurvivalEnemyType::Skull)
	{
		BaseHealth = 22.0f;
		TypeSpeedBonus = 35.0f;
		ExpValue = 4;
		VisualScale = 1.08f;
	}

	if (bBoss)
	{
		MaxHealth = 180.0f * (1.0f + ElapsedTime / 120.0f);
		MoveSpeed = (190.0f + TypeSpeedBonus) * 0.72f;
		ExpValue = 0;
		VisualScale *= 1.5f;
	}
	else
	{
		MaxHealth = BaseHealth * (1.0f + ElapsedTime / 180.0f);
		MoveSpeed = 190.0f + TypeSpeedBonus + ElapsedTime * 2.6f;
	}

	Health = MaxHealth;
	CollisionSphere->SetSphereRadius(34.0f * VisualScale);
	ProxyBody->SetRelativeScale3D(FVector(0.7f, 0.7f, 0.9f) * VisualScale);
}

void AEnemyBase::UpdateTargetPlayer()
{
	TargetPlayer = Cast<AAntonioCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
}

void AEnemyBase::MoveTowardPlayer(float DeltaSeconds)
{
	if (!TargetPlayer)
	{
		return;
	}

	const FVector Current = GetActorLocation();
	FVector ToPlayer = TargetPlayer->GetActorLocation() - Current;
	ToPlayer.Z = 0.0f;

	if (ToPlayer.IsNearlyZero())
	{
		return;
	}

	const FVector Direction = ToPlayer.GetSafeNormal();
	FVector NextLocation = Current + Direction * MoveSpeed * DeltaSeconds;
	NextLocation.Z = FixedZ;
	SetActorLocation(NextLocation);
	SetActorRotation(FRotator(0.0f, Direction.Rotation().Yaw, 0.0f));
}

void AEnemyBase::DropExperienceGem()
{
	if (ExpValue <= 0)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	TSubclassOf<AExperienceGem> GemClass = ExperienceGemClass;
	if (!GemClass)
	{
		GemClass = AExperienceGem::StaticClass();
	}
	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FVector SpawnLocation = GetActorLocation();
	SpawnLocation.Z = 26.0f;

	AExperienceGem* Gem = World->SpawnActor<AExperienceGem>(GemClass, SpawnLocation, FRotator::ZeroRotator, Params);
	if (Gem)
	{
		Gem->SetExpValue(ExpValue);
	}
}
