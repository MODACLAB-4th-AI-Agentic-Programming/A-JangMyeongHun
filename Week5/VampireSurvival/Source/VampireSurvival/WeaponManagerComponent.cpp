// Copyright Epic Games, Inc. All Rights Reserved.

#include "WeaponManagerComponent.h"

#include "AntonioCharacter.h"
#include "AreaEffectBase.h"
#include "DrawDebugHelpers.h"
#include "EnemyBase.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "ProjectileBase.h"

UWeaponManagerComponent::UWeaponManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UWeaponManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	AntonioOwner = Cast<AAntonioCharacter>(GetOwner());
	if (bResetWeaponsOnBeginPlay)
	{
		OwnedWeapons.Reset();
	}
	AddDefaultWhip();
	if (bGrantAllWeaponsOnBeginPlay)
	{
		GrantAllWeaponsForTesting();
	}
}

void UWeaponManagerComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	for (FSurvivalWeaponData& Weapon : OwnedWeapons)
	{
		UpdateWeapon(Weapon, DeltaTime);
	}
}

void UWeaponManagerComponent::AddDefaultWhip()
{
	if (!HasWeapon(ESurvivalWeaponId::Whip))
	{
		OwnedWeapons.Add(MakeDefaultWeapon(ESurvivalWeaponId::Whip));
	}
}

bool UWeaponManagerComponent::LevelUpWeapon(ESurvivalWeaponId WeaponId)
{
	FSurvivalWeaponData* Weapon = FindWeapon(WeaponId);
	if (!Weapon)
	{
		OwnedWeapons.Add(MakeDefaultWeapon(WeaponId));
		return true;
	}

	if (Weapon->Level >= Weapon->MaxLevel)
	{
		return false;
	}

	Weapon->Level += 1;

	if (WeaponId == ESurvivalWeaponId::Whip)
	{
		if (Weapon->Level == 2)
		{
			Weapon->Amount = 2;
		}
		if (Weapon->Level == 3 || Weapon->Level == 5 || Weapon->Level == 7 || Weapon->Level == 8)
		{
			Weapon->Damage += 5.0f;
		}
		if (Weapon->Level == 4 || Weapon->Level == 6)
		{
			Weapon->Area += 70.0f;
			Weapon->Width += 12.0f;
		}
	}
	else
	{
		if (Weapon->Level == 2 || Weapon->Level == 5)
		{
			Weapon->Amount += 1;
		}
		if (Weapon->Level == 3 || Weapon->Level == 6 || Weapon->Level == 8)
		{
			Weapon->Damage += Weapon->Damage * 0.28f + 2.0f;
		}
		if (Weapon->Level == 4)
		{
			Weapon->Cooldown *= 0.82f;
			Weapon->Area += 28.0f;
		}
		if (Weapon->Level == 7)
		{
			Weapon->Duration += 0.45f;
			Weapon->ProjectileLimit += 2;
		}
	}

	return true;
}

void UWeaponManagerComponent::GrantAllWeaponsForTesting()
{
	for (uint8 WeaponIndex = static_cast<uint8>(ESurvivalWeaponId::Whip); WeaponIndex <= static_cast<uint8>(ESurvivalWeaponId::Runetracer); ++WeaponIndex)
	{
		const ESurvivalWeaponId WeaponId = static_cast<ESurvivalWeaponId>(WeaponIndex);
		if (!HasWeapon(WeaponId))
		{
			OwnedWeapons.Add(MakeDefaultWeapon(WeaponId));
		}
	}
}

void UWeaponManagerComponent::SetGrantAllWeaponsOnBeginPlay(bool bEnabled)
{
	bGrantAllWeaponsOnBeginPlay = bEnabled;
}

void UWeaponManagerComponent::ResetToDefaultWhipOnly()
{
	OwnedWeapons.Reset();
	AddDefaultWhip();
}

TArray<FSurvivalWeaponData> UWeaponManagerComponent::GrantRandomWeaponRewards(int32 RewardCount)
{
	TArray<FSurvivalWeaponData> GrantedRewards;
	for (int32 RewardIndex = 0; RewardIndex < RewardCount; ++RewardIndex)
	{
		TArray<ESurvivalWeaponId> EligibleWeapons = GetRewardEligibleWeapons();
		if (EligibleWeapons.Num() == 0)
		{
			break;
		}

		const ESurvivalWeaponId PickedWeapon = EligibleWeapons[FMath::RandRange(0, EligibleWeapons.Num() - 1)];
		if (LevelUpWeapon(PickedWeapon))
		{
			if (const FSurvivalWeaponData* Weapon = FindWeapon(PickedWeapon))
			{
				GrantedRewards.Add(*Weapon);
			}
		}
	}

	return GrantedRewards;
}

TArray<FSurvivalWeaponData> UWeaponManagerComponent::GetLevelUpRewardChoices(int32 ChoiceCount) const
{
	TArray<FSurvivalWeaponData> Choices;
	TArray<ESurvivalWeaponId> EligibleWeapons = GetRewardEligibleWeapons();
	const int32 TargetCount = FMath::Max(0, ChoiceCount);

	for (int32 ChoiceIndex = 0; ChoiceIndex < TargetCount && EligibleWeapons.Num() > 0; ++ChoiceIndex)
	{
		const int32 PickIndex = FMath::RandRange(0, EligibleWeapons.Num() - 1);
		const ESurvivalWeaponId PickedWeapon = EligibleWeapons[PickIndex];
		EligibleWeapons.RemoveAtSwap(PickIndex);

		if (const FSurvivalWeaponData* OwnedWeapon = FindWeapon(PickedWeapon))
		{
			Choices.Add(*OwnedWeapon);
		}
		else
		{
			FSurvivalWeaponData NewWeaponChoice = MakeDefaultWeapon(PickedWeapon);
			NewWeaponChoice.Level = 0;
			Choices.Add(NewWeaponChoice);
		}
	}

	return Choices;
}

bool UWeaponManagerComponent::HasWeapon(ESurvivalWeaponId WeaponId) const
{
	for (const FSurvivalWeaponData& Weapon : OwnedWeapons)
	{
		if (Weapon.Id == WeaponId)
		{
			return true;
		}
	}
	return false;
}

FSurvivalWeaponData UWeaponManagerComponent::MakeDefaultWeapon(ESurvivalWeaponId WeaponId) const
{
	FSurvivalWeaponData Weapon;
	Weapon.Id = WeaponId;

	if (WeaponId == ESurvivalWeaponId::Whip)
	{
		Weapon.DisplayName = TEXT("Whip");
		Weapon.Level = 1;
		Weapon.MaxLevel = 8;
		Weapon.Cooldown = 1.0f;
		Weapon.Timer = 0.15f;
		Weapon.Damage = 11.0f;
		Weapon.Amount = 1;
		Weapon.Area = 260.0f;
		Weapon.Width = 90.0f;
		Weapon.Duration = 0.24f;
		Weapon.ProjectileLimit = 2;
	}
	else if (WeaponId == ESurvivalWeaponId::MagicWand)
	{
		Weapon.DisplayName = TEXT("Magic Wand");
		Weapon.Cooldown = 1.15f;
		Weapon.Timer = 0.35f;
		Weapon.Damage = 10.0f;
		Weapon.Amount = 1;
		Weapon.Area = 16.0f;
		Weapon.Duration = 1.7f;
		Weapon.ProjectileLimit = 18;
	}
	else if (WeaponId == ESurvivalWeaponId::Knife)
	{
		Weapon.DisplayName = TEXT("Knife");
		Weapon.Cooldown = 0.72f;
		Weapon.Timer = 0.2f;
		Weapon.Damage = 8.0f;
		Weapon.Amount = 1;
		Weapon.Area = 12.0f;
		Weapon.Duration = 1.05f;
		Weapon.ProjectileLimit = 28;
	}
	else if (WeaponId == ESurvivalWeaponId::Axe)
	{
		Weapon.DisplayName = TEXT("Axe");
		Weapon.Cooldown = 1.75f;
		Weapon.Timer = 0.45f;
		Weapon.Damage = 20.0f;
		Weapon.Amount = 1;
		Weapon.Area = 24.0f;
		Weapon.Duration = 2.0f;
		Weapon.ProjectileLimit = 12;
	}
	else if (WeaponId == ESurvivalWeaponId::Cross)
	{
		Weapon.DisplayName = TEXT("Cross");
		Weapon.Cooldown = 1.35f;
		Weapon.Timer = 0.4f;
		Weapon.Damage = 14.0f;
		Weapon.Amount = 1;
		Weapon.Area = 20.0f;
		Weapon.Duration = 1.85f;
		Weapon.ProjectileLimit = 12;
	}
	else if (WeaponId == ESurvivalWeaponId::KingBible)
	{
		Weapon.DisplayName = TEXT("King Bible");
		Weapon.Cooldown = 3.4f;
		Weapon.Timer = 0.6f;
		Weapon.Damage = 8.0f;
		Weapon.Amount = 2;
		Weapon.Area = 180.0f;
		Weapon.Duration = 2.8f;
		Weapon.ProjectileLimit = 16;
	}
	else if (WeaponId == ESurvivalWeaponId::FireWand)
	{
		Weapon.DisplayName = TEXT("Fire Wand");
		Weapon.Cooldown = 1.7f;
		Weapon.Timer = 0.5f;
		Weapon.Damage = 26.0f;
		Weapon.Amount = 1;
		Weapon.Area = 22.0f;
		Weapon.Duration = 1.45f;
		Weapon.ProjectileLimit = 10;
	}
	else if (WeaponId == ESurvivalWeaponId::Garlic)
	{
		Weapon.DisplayName = TEXT("Garlic");
		Weapon.Cooldown = 0.42f;
		Weapon.Timer = 0.1f;
		Weapon.Damage = 3.0f;
		Weapon.Amount = 1;
		Weapon.Area = 175.0f;
		Weapon.Duration = 0.18f;
		Weapon.ProjectileLimit = 0;
	}
	else if (WeaponId == ESurvivalWeaponId::SantaWater)
	{
		Weapon.DisplayName = TEXT("Santa Water");
		Weapon.Cooldown = 2.35f;
		Weapon.Timer = 0.7f;
		Weapon.Damage = 5.0f;
		Weapon.Amount = 1;
		Weapon.Area = 150.0f;
		Weapon.Duration = 3.0f;
		Weapon.ProjectileLimit = 8;
	}
	else if (WeaponId == ESurvivalWeaponId::Runetracer)
	{
		Weapon.DisplayName = TEXT("Runetracer");
		Weapon.Cooldown = 1.65f;
		Weapon.Timer = 0.45f;
		Weapon.Damage = 12.0f;
		Weapon.Amount = 1;
		Weapon.Area = 18.0f;
		Weapon.Duration = 3.3f;
		Weapon.ProjectileLimit = 10;
	}

	return Weapon;
}

FSurvivalWeaponData* UWeaponManagerComponent::FindWeapon(ESurvivalWeaponId WeaponId)
{
	for (FSurvivalWeaponData& Weapon : OwnedWeapons)
	{
		if (Weapon.Id == WeaponId)
		{
			return &Weapon;
		}
	}
	return nullptr;
}

const FSurvivalWeaponData* UWeaponManagerComponent::FindWeapon(ESurvivalWeaponId WeaponId) const
{
	for (const FSurvivalWeaponData& Weapon : OwnedWeapons)
	{
		if (Weapon.Id == WeaponId)
		{
			return &Weapon;
		}
	}
	return nullptr;
}

TArray<ESurvivalWeaponId> UWeaponManagerComponent::GetRewardEligibleWeapons() const
{
	TArray<ESurvivalWeaponId> EligibleWeapons;
	for (uint8 WeaponIndex = static_cast<uint8>(ESurvivalWeaponId::Whip); WeaponIndex <= static_cast<uint8>(ESurvivalWeaponId::Runetracer); ++WeaponIndex)
	{
		const ESurvivalWeaponId WeaponId = static_cast<ESurvivalWeaponId>(WeaponIndex);
		const FSurvivalWeaponData* Weapon = FindWeapon(WeaponId);
		if (!Weapon || Weapon->Level < Weapon->MaxLevel)
		{
			EligibleWeapons.Add(WeaponId);
		}
	}

	return EligibleWeapons;
}

void UWeaponManagerComponent::UpdateWeapon(FSurvivalWeaponData& Weapon, float DeltaTime)
{
	Weapon.Timer -= DeltaTime;
	if (Weapon.Timer > 0.0f)
	{
		return;
	}

	FireWeapon(Weapon);
	Weapon.Timer += FMath::Max(0.01f, Weapon.Cooldown);
}

void UWeaponManagerComponent::FireWeapon(FSurvivalWeaponData& Weapon)
{
	if (Weapon.Id == ESurvivalWeaponId::Whip)
	{
		FireWhip(Weapon);
		return;
	}
	if (Weapon.Id == ESurvivalWeaponId::Garlic)
	{
		FireGarlic(Weapon);
		return;
	}
	if (Weapon.Id == ESurvivalWeaponId::SantaWater)
	{
		FireSantaWater(Weapon);
		return;
	}

	FireProjectileWeapon(Weapon);
}

void UWeaponManagerComponent::FireWhip(FSurvivalWeaponData& Weapon)
{
	if (!AntonioOwner)
	{
		AntonioOwner = Cast<AAntonioCharacter>(GetOwner());
	}
	if (!AntonioOwner)
	{
		return;
	}

	const FVector Direction = AntonioOwner->GetLastMoveDirection().GetSafeNormal();
	ApplyWhipHitBox(Weapon, Direction.IsNearlyZero() ? FVector::ForwardVector : Direction);

	if (Weapon.Amount >= 2)
	{
		ApplyWhipHitBox(Weapon, -Direction);
	}
}

void UWeaponManagerComponent::ApplyWhipHitBox(const FSurvivalWeaponData& Weapon, const FVector& Direction)
{
	UWorld* World = GetWorld();
	if (!World || !AntonioOwner)
	{
		return;
	}

	const FVector Forward2D = FVector(Direction.X, Direction.Y, 0.0f).GetSafeNormal();
	if (Forward2D.IsNearlyZero())
	{
		return;
	}

	const FVector Right2D = FVector(-Forward2D.Y, Forward2D.X, 0.0f);
	const FVector OwnerLocation = AntonioOwner->GetActorLocation();
	const FVector Center = OwnerLocation + Forward2D * (Weapon.Area * 0.5f + 70.0f);
	const FVector Extents(Weapon.Area * 0.5f, Weapon.Width * 0.5f, 120.0f);
	const FQuat Rotation = FRotationMatrix::MakeFromXY(Forward2D, Right2D).ToQuat();

	TSet<AEnemyBase*> HitEnemies;
	auto TryHitEnemy = [&](AEnemyBase* Enemy)
	{
		if (Enemy && !Enemy->IsDead() && !HitEnemies.Contains(Enemy))
		{
			Enemy->ApplyEnemyDamage(Weapon.Damage);
			HitEnemies.Add(Enemy);
		}
	};

	TArray<FOverlapResult> Overlaps;
	FCollisionShape Box = FCollisionShape::MakeBox(Extents);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(WhipOverlap), false, AntonioOwner);
	FCollisionObjectQueryParams ObjectQueryParams;
	ObjectQueryParams.AddObjectTypesToQuery(ECC_Pawn);
	World->OverlapMultiByObjectType(Overlaps, Center, Rotation, ObjectQueryParams, Box, QueryParams);

	for (const FOverlapResult& Result : Overlaps)
	{
		TryHitEnemy(Cast<AEnemyBase>(Result.GetActor()));
	}

	TArray<AActor*> EnemyActors;
	UGameplayStatics::GetAllActorsOfClass(World, AEnemyBase::StaticClass(), EnemyActors);
	for (AActor* Actor : EnemyActors)
	{
		AEnemyBase* Enemy = Cast<AEnemyBase>(Actor);
		if (!Enemy || Enemy->IsDead() || HitEnemies.Contains(Enemy))
		{
			continue;
		}

		const FVector ToEnemy = Enemy->GetActorLocation() - Center;
		const float LocalForward = FVector::DotProduct(ToEnemy, Forward2D);
		const float LocalRight = FVector::DotProduct(ToEnemy, Right2D);
		const FBox EnemyBounds = Enemy->GetComponentsBoundingBox();
		const FVector EnemyExtent = EnemyBounds.GetExtent();
		const float EnemyRadius2D = FMath::Max(EnemyExtent.X, EnemyExtent.Y);

		if (FMath::Abs(LocalForward) <= Extents.X + EnemyRadius2D &&
			FMath::Abs(LocalRight) <= Extents.Y + EnemyRadius2D &&
			FMath::Abs(ToEnemy.Z) <= Extents.Z + EnemyExtent.Z)
		{
			TryHitEnemy(Enemy);
		}
	}

	if (bDrawWhipDebug)
	{
		DrawDebugBox(World, Center, Extents, Rotation, FColor::Silver, false, WhipDebugLife, 0, 3.0f);
	}
}

void UWeaponManagerComponent::FireProjectileWeapon(FSurvivalWeaponData& Weapon)
{
	if (!AntonioOwner)
	{
		AntonioOwner = Cast<AAntonioCharacter>(GetOwner());
	}
	if (!AntonioOwner)
	{
		return;
	}

	for (int32 Index = 0; Index < Weapon.Amount; ++Index)
	{
		FVector Direction = AntonioOwner->GetLastMoveDirection();
		float Speed = 780.0f;
		int32 Pierce = 0;
		float LifeTime = Weapon.Duration;
		uint8 Behavior = static_cast<uint8>(ESurvivalProjectileBehavior::Straight);

		if (Weapon.Id == ESurvivalWeaponId::MagicWand)
		{
			if (AEnemyBase* Enemy = FindNearestEnemy())
			{
				Direction = Enemy->GetActorLocation() - AntonioOwner->GetActorLocation();
			}
			Speed = 720.0f;
			Pierce = FMath::Max(0, Weapon.Level / 4);
		}
		else if (Weapon.Id == ESurvivalWeaponId::Axe)
		{
			Direction = FVector(-0.4f + Index * 0.25f, FMath::FRandRange(-0.35f, 0.35f), 0.0f);
			Speed = 420.0f;
			Pierce = 2 + Weapon.Level / 3;
			Behavior = static_cast<uint8>(ESurvivalProjectileBehavior::AxeArc);
		}
		else if (Weapon.Id == ESurvivalWeaponId::Cross)
		{
			if (AEnemyBase* Enemy = FindNearestEnemy())
			{
				Direction = Enemy->GetActorLocation() - AntonioOwner->GetActorLocation();
			}
			Speed = 640.0f;
			Pierce = 3 + Weapon.Level / 2;
			Behavior = static_cast<uint8>(ESurvivalProjectileBehavior::Boomerang);
		}
		else if (Weapon.Id == ESurvivalWeaponId::KingBible)
		{
			Direction = FVector::RightVector;
			Speed = 520.0f + Weapon.Level * 30.0f;
			Pierce = 9999;
			LifeTime = Weapon.Duration;
			Behavior = static_cast<uint8>(ESurvivalProjectileBehavior::Orbit);
		}
		else if (Weapon.Id == ESurvivalWeaponId::FireWand)
		{
			if (AEnemyBase* Enemy = FindRandomEnemy())
			{
				Direction = Enemy->GetActorLocation() - AntonioOwner->GetActorLocation();
			}
			Speed = 600.0f + Weapon.Level * 28.0f;
			Pierce = 1;
		}
		else if (Weapon.Id == ESurvivalWeaponId::Runetracer)
		{
			Direction = FVector(FMath::FRandRange(-1.0f, 1.0f), FMath::FRandRange(-1.0f, 1.0f), 0.0f);
			Speed = 520.0f + Weapon.Level * 35.0f;
			Pierce = 9999;
			Behavior = static_cast<uint8>(ESurvivalProjectileBehavior::Runetracer);
		}
		else if (Weapon.Id == ESurvivalWeaponId::Knife)
		{
			Speed = 960.0f + Weapon.Level * 25.0f;
			Pierce = FMath::Max(0, Weapon.Level / 3);
		}

		Direction.Z = 0.0f;
		if (!Direction.Normalize())
		{
			Direction = FVector::ForwardVector;
		}

		const float Spread = (Index - (Weapon.Amount - 1) * 0.5f) * 0.16f;
		const FVector SpreadDirection = FVector(
			Direction.X * FMath::Cos(Spread) - Direction.Y * FMath::Sin(Spread),
			Direction.X * FMath::Sin(Spread) + Direction.Y * FMath::Cos(Spread),
			0.0f).GetSafeNormal();

		SpawnProjectile(Weapon, SpreadDirection, Speed, Pierce, FMath::Max(10.0f, Weapon.Area), LifeTime, Behavior);
	}
}

void UWeaponManagerComponent::FireGarlic(FSurvivalWeaponData& Weapon)
{
	ApplyCircleDamage(Weapon.Area, Weapon.Damage);
	if (UWorld* World = GetWorld())
	{
		DrawDebugCircle(World, AntonioOwner ? AntonioOwner->GetActorLocation() : GetOwner()->GetActorLocation(), Weapon.Area, 64, FColor(120, 255, 120), false, Weapon.Cooldown, 0, 2.0f, FVector::ForwardVector, FVector::RightVector, false);
	}
}

void UWeaponManagerComponent::FireSantaWater(FSurvivalWeaponData& Weapon)
{
	if (!AntonioOwner)
	{
		AntonioOwner = Cast<AAntonioCharacter>(GetOwner());
	}
	if (!AntonioOwner)
	{
		return;
	}

	for (int32 Index = 0; Index < Weapon.Amount; ++Index)
	{
		const float Angle = FMath::FRandRange(0.0f, 2.0f * PI);
		const float Distance = FMath::FRandRange(120.0f, 460.0f);
		FVector Location = AntonioOwner->GetActorLocation() + FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.0f) * Distance;
		Location.Z = 34.0f;
		SpawnAreaEffect(Location, Weapon.Area, Weapon.Damage, 0.35f, Weapon.Duration);
	}
}

void UWeaponManagerComponent::ApplyCircleDamage(float Radius, float Damage)
{
	UWorld* World = GetWorld();
	if (!World || !AntonioOwner)
	{
		return;
	}

	TArray<FOverlapResult> Overlaps;
	FCollisionShape Sphere = FCollisionShape::MakeSphere(Radius);
	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(GarlicOverlap), false, AntonioOwner);
	World->OverlapMultiByChannel(Overlaps, AntonioOwner->GetActorLocation(), FQuat::Identity, ECC_Pawn, Sphere, QueryParams);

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
}

AEnemyBase* UWeaponManagerComponent::FindNearestEnemy() const
{
	UWorld* World = GetWorld();
	if (!World || !AntonioOwner)
	{
		return nullptr;
	}

	TArray<AActor*> Enemies;
	UGameplayStatics::GetAllActorsOfClass(World, AEnemyBase::StaticClass(), Enemies);

	AEnemyBase* BestEnemy = nullptr;
	float BestDistanceSq = TNumericLimits<float>::Max();
	const FVector OwnerLocation = AntonioOwner->GetActorLocation();
	for (AActor* Actor : Enemies)
	{
		AEnemyBase* Enemy = Cast<AEnemyBase>(Actor);
		if (!Enemy || Enemy->IsDead())
		{
			continue;
		}

		const float DistanceSq = FVector::DistSquared2D(OwnerLocation, Enemy->GetActorLocation());
		if (DistanceSq < BestDistanceSq)
		{
			BestDistanceSq = DistanceSq;
			BestEnemy = Enemy;
		}
	}

	return BestEnemy;
}

AEnemyBase* UWeaponManagerComponent::FindRandomEnemy() const
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	TArray<AActor*> EnemyActors;
	UGameplayStatics::GetAllActorsOfClass(World, AEnemyBase::StaticClass(), EnemyActors);
	TArray<AEnemyBase*> AliveEnemies;
	for (AActor* Actor : EnemyActors)
	{
		AEnemyBase* Enemy = Cast<AEnemyBase>(Actor);
		if (Enemy && !Enemy->IsDead())
		{
			AliveEnemies.Add(Enemy);
		}
	}

	return AliveEnemies.Num() > 0 ? AliveEnemies[FMath::RandRange(0, AliveEnemies.Num() - 1)] : nullptr;
}

AProjectileBase* UWeaponManagerComponent::SpawnProjectile(const FSurvivalWeaponData& Weapon, const FVector& Direction, float Speed, int32 Pierce, float Radius, float LifeTime, uint8 Behavior)
{
	UWorld* World = GetWorld();
	if (!World || !AntonioOwner)
	{
		return nullptr;
	}

	TSubclassOf<AProjectileBase> SpawnClass = ProjectileClass;
	if (!SpawnClass)
	{
		SpawnClass = AProjectileBase::StaticClass();
	}

	FActorSpawnParameters Params;
	Params.Owner = AntonioOwner;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FVector SpawnLocation = AntonioOwner->GetActorLocation() + Direction * 70.0f;
	SpawnLocation.Z = 48.0f;
	AProjectileBase* Projectile = World->SpawnActor<AProjectileBase>(SpawnClass, SpawnLocation, Direction.Rotation(), Params);
	if (Projectile)
	{
		Projectile->InitializeProjectile(AntonioOwner, Weapon.Id, static_cast<ESurvivalProjectileBehavior>(Behavior), Direction * Speed, Weapon.Damage, Pierce, LifeTime, Radius, Weapon.Area);
	}

	return Projectile;
}

void UWeaponManagerComponent::SpawnAreaEffect(const FVector& Location, float Radius, float Damage, float TickInterval, float LifeTime)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	TSubclassOf<AAreaEffectBase> SpawnClass = AreaEffectClass;
	if (!SpawnClass)
	{
		SpawnClass = AAreaEffectBase::StaticClass();
	}

	FActorSpawnParameters Params;
	Params.Owner = AntonioOwner;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	AAreaEffectBase* AreaEffect = World->SpawnActor<AAreaEffectBase>(SpawnClass, Location, FRotator::ZeroRotator, Params);
	if (AreaEffect)
	{
		AreaEffect->InitializeArea(AntonioOwner, Radius, Damage, TickInterval, LifeTime);
	}
}
