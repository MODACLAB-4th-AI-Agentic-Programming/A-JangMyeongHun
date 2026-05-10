// Copyright Epic Games, Inc. All Rights Reserved.

#include "SpawnManager.h"

#include "AntonioCharacter.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "WeaponManagerComponent.h"

ASpawnManager::ASpawnManager()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ASpawnManager::BeginPlay()
{
	Super::BeginPlay();

	UpdateTargetPlayer();
	SpawnTimer = 0.0f;
	BossTimer = BossSpawnInterval;
}

void ASpawnManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	ElapsedTime += DeltaSeconds;
	ClearDeadEnemyReferences();

	if (!bSpawningEnabled)
	{
		return;
	}

	if (!TargetPlayer || TargetPlayer->IsPendingKillPending())
	{
		UpdateTargetPlayer();
	}

	if (!TargetPlayer)
	{
		return;
	}

	UpdateBossSpawning(DeltaSeconds);

	SpawnTimer -= DeltaSeconds;
	const float SpawnInterval = GetCurrentSpawnInterval();

	while (SpawnTimer <= 0.0f && AliveEnemies.Num() < EnemyMaxCount)
	{
		SpawnEnemy(PickEnemyType(), false);
		SpawnTimer += SpawnInterval;
	}

	if (AliveEnemies.Num() >= EnemyMaxCount)
	{
		SpawnTimer = FMath::Max(SpawnTimer, SpawnInterval * 0.35f);
	}
}

AEnemyBase* ASpawnManager::SpawnEnemy(ESurvivalEnemyType EnemyType, bool bAsBoss)
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	TSubclassOf<AEnemyBase> EnemyClass = bAsBoss && BossClass ? BossClass : GetClassForType(EnemyType);
	if (!EnemyClass)
	{
		EnemyClass = AEnemyBase::StaticClass();
	}

	const FVector SpawnLocation = PickSpawnLocation();
	const FRotator SpawnRotation = FRotator::ZeroRotator;

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AEnemyBase* Enemy = World->SpawnActor<AEnemyBase>(EnemyClass, SpawnLocation, SpawnRotation, Params);
	if (!Enemy)
	{
		return nullptr;
	}

	Enemy->InitializeEnemy(EnemyType, ElapsedTime, bAsBoss);
	Enemy->OnEnemyDied.AddDynamic(this, &ASpawnManager::HandleEnemyDied);
	AliveEnemies.Add(Enemy);
	OnEnemySpawned.Broadcast(Enemy);
	return Enemy;
}

void ASpawnManager::ClearDeadEnemyReferences()
{
	AliveEnemies.RemoveAll([](const TObjectPtr<AEnemyBase>& Enemy)
	{
		return !IsValid(Enemy) || Enemy->IsDead();
	});
}

void ASpawnManager::SetSpawningEnabled(bool bEnabled)
{
	bSpawningEnabled = bEnabled;
}

void ASpawnManager::HandleEnemyDied(AEnemyBase* Enemy)
{
	const bool bWasBoss = Enemy && Enemy->IsBoss();
	++KillCount;
	AliveEnemies.Remove(Enemy);
	OnManagedEnemyDied.Broadcast(Enemy);

	if (bWasBoss)
	{
		GrantBossReward();
	}
}

void ASpawnManager::UpdateTargetPlayer()
{
	TargetPlayer = Cast<AAntonioCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
}

void ASpawnManager::UpdateBossSpawning(float DeltaSeconds)
{
	if (!bBossSpawningEnabled)
	{
		return;
	}

	BossTimer -= DeltaSeconds;
	while (BossTimer <= 0.0f)
	{
		SpawnEnemy(PickEnemyType(), true);
		BossTimer += BossSpawnInterval;
	}
}

void ASpawnManager::GrantBossReward()
{
	if (!TargetPlayer || TargetPlayer->IsPendingKillPending())
	{
		UpdateTargetPlayer();
	}
	if (!TargetPlayer)
	{
		return;
	}

	UWeaponManagerComponent* WeaponManager = TargetPlayer->GetWeaponManager();
	if (!WeaponManager)
	{
		return;
	}

	const int32 RewardCount = PickBossRewardCount();
	const TArray<FSurvivalWeaponData> Rewards = WeaponManager->GrantRandomWeaponRewards(RewardCount);
	OnBossRewardGranted.Broadcast(Rewards);
}

int32 ASpawnManager::PickBossRewardCount() const
{
	const int32 Roll = FMath::RandRange(0, 2);
	if (Roll == 0)
	{
		return 1;
	}
	if (Roll == 1)
	{
		return 3;
	}
	return 5;
}

float ASpawnManager::GetCurrentSpawnInterval() const
{
	return FMath::Max(EnemySpawnMinInterval, EnemySpawnBaseInterval - ElapsedTime * 0.012f);
}

ESurvivalEnemyType ASpawnManager::PickEnemyType() const
{
	const float Roll = FMath::FRand();
	if (ElapsedTime > 45.0f && Roll > 0.72f)
	{
		return ESurvivalEnemyType::Skull;
	}
	if (ElapsedTime > 18.0f && Roll > 0.62f)
	{
		return ESurvivalEnemyType::Bat;
	}
	return ESurvivalEnemyType::Ghoul;
}

TSubclassOf<AEnemyBase> ASpawnManager::GetClassForType(ESurvivalEnemyType EnemyType) const
{
	if (EnemyType == ESurvivalEnemyType::Bat && BatClass)
	{
		return BatClass;
	}
	if (EnemyType == ESurvivalEnemyType::Skull && SkullClass)
	{
		return SkullClass;
	}
	if (GhoulClass)
	{
		return GhoulClass;
	}
	return AEnemyBase::StaticClass();
}

FVector ASpawnManager::PickSpawnLocation() const
{
	const FVector Center = TargetPlayer ? TargetPlayer->GetActorLocation() : GetActorLocation();
	const float Angle = FMath::FRandRange(0.0f, 2.0f * PI);
	const float Distance = SpawnDistance + FMath::FRandRange(-SpawnDistanceJitter, SpawnDistanceJitter);
	FVector Location = Center + FVector(FMath::Cos(Angle) * Distance, FMath::Sin(Angle) * Distance, 0.0f);
	Location.Z = SpawnZ;
	return Location;
}
