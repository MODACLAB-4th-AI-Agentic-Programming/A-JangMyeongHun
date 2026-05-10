// Copyright Epic Games, Inc. All Rights Reserved.

#include "AreaEffectBase.h"

#include "AntonioCharacter.h"
#include "DrawDebugHelpers.h"
#include "EnemyBase.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"

AAreaEffectBase::AAreaEffectBase()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAreaEffectBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	Age += DeltaSeconds;
	DamageTimer -= DeltaSeconds;

	if (DamageTimer <= 0.0f)
	{
		ApplyAreaDamage();
		DamageTimer += TickInterval;
	}

	if (Age >= LifeTime)
	{
		Destroy();
	}
}

void AAreaEffectBase::InitializeArea(AAntonioCharacter* InOwner, float InRadius, float InDamage, float InTickInterval, float InLifeTime)
{
	OwningAntonio = InOwner;
	Radius = FMath::Max(8.0f, InRadius);
	Damage = FMath::Max(0.0f, InDamage);
	TickInterval = FMath::Max(0.02f, InTickInterval);
	LifeTime = FMath::Max(0.05f, InLifeTime);
}

void AAreaEffectBase::ApplyAreaDamage()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(Radius);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(AreaEffectOverlap), false, this);
	World->OverlapMultiByChannel(Overlaps, GetActorLocation(), FQuat::Identity, ECC_Pawn, Sphere, QueryParams);

	TSet<AEnemyBase*> HitEnemies;
	for (const FOverlapResult& Result : Overlaps)
	{
		AEnemyBase* Enemy = Cast<AEnemyBase>(Result.GetActor());
		if (Enemy && !Enemy->IsDead() && !HitEnemies.Contains(Enemy))
		{
			Enemy->ApplyEnemyDamage(Damage);
			HitEnemies.Add(Enemy);
		}
	}

	DrawDebugCircle(World, GetActorLocation(), Radius, 48, FColor(80, 180, 255), false, TickInterval, 0, 2.0f, FVector::ForwardVector, FVector::RightVector, false);
}
