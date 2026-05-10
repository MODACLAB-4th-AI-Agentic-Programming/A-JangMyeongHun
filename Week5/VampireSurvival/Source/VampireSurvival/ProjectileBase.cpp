// Copyright Epic Games, Inc. All Rights Reserved.

#include "ProjectileBase.h"

#include "AntonioCharacter.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "EnemyBase.h"
#include "Engine/OverlapResult.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "UObject/ConstructorHelpers.h"

AProjectileBase::AProjectileBase()
{
	PrimaryActorTick.bCanEverTick = true;

	HitSphere = CreateDefaultSubobject<USphereComponent>(TEXT("HitSphere"));
	SetRootComponent(HitSphere);
	HitSphere->InitSphereRadius(Radius);
	HitSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	HitSphere->SetCollisionResponseToAllChannels(ECR_Overlap);
	HitSphere->SetGenerateOverlapEvents(true);

	ProxyBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProxyBody"));
	ProxyBody->SetupAttachment(RootComponent);
	ProxyBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ProxyBody->SetRelativeScale3D(FVector(0.18f, 0.18f, 0.18f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		ProxyBody->SetStaticMesh(SphereMesh.Object);
	}
}

void AProjectileBase::BeginPlay()
{
	Super::BeginPlay();

	FVector Location = GetActorLocation();
	Location.Z = FixedZ;
	SetActorLocation(Location);
}

void AProjectileBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Age += DeltaSeconds;
	if (Age >= LifeTime)
	{
		Destroy();
		return;
	}

	UpdateMovement(DeltaSeconds);
	DamageOverlappingEnemies();
}

void AProjectileBase::InitializeProjectile(AAntonioCharacter* InOwner, ESurvivalWeaponId InWeaponId, ESurvivalProjectileBehavior InBehavior,
	FVector InVelocity, float InDamage, int32 InPierce, float InLifeTime, float InRadius, float InArea)
{
	OwningAntonio = InOwner;
	WeaponId = InWeaponId;
	Behavior = InBehavior;
	Velocity = InVelocity;
	StartVelocity = InVelocity;
	Damage = InDamage;
	Pierce = InPierce;
	LifeTime = FMath::Max(0.05f, InLifeTime);
	Radius = FMath::Max(4.0f, InRadius);
	Area = InArea;
	HitSphere->SetSphereRadius(Radius);

	const float VisualScale = Radius / 90.0f;
	ProxyBody->SetRelativeScale3D(FVector(VisualScale, VisualScale, VisualScale));
}

void AProjectileBase::UpdateMovement(float DeltaSeconds)
{
	FVector Location = GetActorLocation();

	if (Behavior == ESurvivalProjectileBehavior::Orbit && OwningAntonio)
	{
		OrbitAngle += DeltaSeconds * FMath::Max(1.0f, Velocity.Size() / 120.0f);
		const float OrbitRadius = FMath::Max(120.0f, Area);
		Location = OwningAntonio->GetActorLocation() + FVector(FMath::Cos(OrbitAngle), FMath::Sin(OrbitAngle), 0.0f) * OrbitRadius;
		Location.Z = FixedZ;
		SetActorLocation(Location, false, nullptr, ETeleportType::TeleportPhysics);
		return;
	}

	if (Behavior == ESurvivalProjectileBehavior::AxeArc)
	{
		Velocity.X += 420.0f * DeltaSeconds;
		Velocity *= FMath::Max(0.2f, 1.0f - DeltaSeconds * 0.12f);
	}
	else if (Behavior == ESurvivalProjectileBehavior::Boomerang && Age > LifeTime * 0.45f && OwningAntonio)
	{
		FVector ToOwner = OwningAntonio->GetActorLocation() - Location;
		ToOwner.Z = 0.0f;
		if (!ToOwner.IsNearlyZero())
		{
			Velocity = ToOwner.GetSafeNormal() * FMath::Max(520.0f, StartVelocity.Size());
		}
	}
	else if (Behavior == ESurvivalProjectileBehavior::Runetracer && OwningAntonio)
	{
		const FVector OwnerLocation = OwningAntonio->GetActorLocation();
		const float Bounds = 900.0f;
		if (FMath::Abs(Location.X - OwnerLocation.X) > Bounds)
		{
			Velocity.X *= -1.0f;
		}
		if (FMath::Abs(Location.Y - OwnerLocation.Y) > Bounds)
		{
			Velocity.Y *= -1.0f;
		}
	}

	Location += Velocity * DeltaSeconds;
	Location.Z = FixedZ;
	SetActorLocation(Location, false, nullptr, ETeleportType::TeleportPhysics);
}

void AProjectileBase::DamageOverlappingEnemies()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(Radius);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ProjectileOverlap), false, this);
	World->OverlapMultiByChannel(Overlaps, GetActorLocation(), FQuat::Identity, ECC_Pawn, Sphere, QueryParams);

	for (const FOverlapResult& Result : Overlaps)
	{
		AEnemyBase* Enemy = Cast<AEnemyBase>(Result.GetActor());
		if (!Enemy || Enemy->IsDead() || HitEnemies.Contains(Enemy))
		{
			continue;
		}

		Enemy->ApplyEnemyDamage(Damage);
		HitEnemies.Add(Enemy);

		if (Behavior != ESurvivalProjectileBehavior::Orbit)
		{
			--Pierce;
			if (Pierce < 0)
			{
				Destroy();
				return;
			}
		}
	}
}
