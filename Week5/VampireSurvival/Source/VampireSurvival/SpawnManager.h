// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyBase.h"
#include "WeaponManagerComponent.h"
#include "SpawnManager.generated.h"

class AAntonioCharacter;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSurvivalEnemySpawnedSignature, AEnemyBase*, Enemy);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSurvivalBossRewardSignature, const TArray<FSurvivalWeaponData>&, Rewards);

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API ASpawnManager : public AActor
{
	GENERATED_BODY()

public:
	ASpawnManager();

	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Spawning")
	AEnemyBase* SpawnEnemy(ESurvivalEnemyType EnemyType, bool bAsBoss = false);

	UFUNCTION(BlueprintCallable, Category = "Survival|Spawning")
	void ClearDeadEnemyReferences();

	UFUNCTION(BlueprintCallable, Category = "Survival|Spawning")
	void SetSpawningEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "Survival|Spawning")
	int32 GetAliveEnemyCount() const { return AliveEnemies.Num(); }

	UFUNCTION(BlueprintPure, Category = "Survival|Spawning")
	int32 GetKillCount() const { return KillCount; }

	UFUNCTION(BlueprintPure, Category = "Survival|Spawning")
	float GetElapsedTime() const { return ElapsedTime; }

	UFUNCTION(BlueprintPure, Category = "Survival|Boss")
	float GetBossTimer() const { return BossTimer; }

	UPROPERTY(BlueprintAssignable, Category = "Survival|Spawning")
	FSurvivalEnemySpawnedSignature OnEnemySpawned;

	UPROPERTY(BlueprintAssignable, Category = "Survival|Spawning")
	FSurvivalEnemyDiedSignature OnManagedEnemyDied;

	UPROPERTY(BlueprintAssignable, Category = "Survival|Boss")
	FSurvivalBossRewardSignature OnBossRewardGranted;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Classes")
	TSubclassOf<AEnemyBase> GhoulClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Classes")
	TSubclassOf<AEnemyBase> BatClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Classes")
	TSubclassOf<AEnemyBase> SkullClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Classes")
	TSubclassOf<AEnemyBase> BossClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Spawning", meta = (ClampMin = "0.05"))
	float EnemySpawnBaseInterval = 1.08f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Spawning", meta = (ClampMin = "0.05"))
	float EnemySpawnMinInterval = 0.26f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Spawning", meta = (ClampMin = "0"))
	int32 EnemyMaxCount = 90;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Spawning", meta = (ClampMin = "100"))
	float SpawnDistance = 1200.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Spawning", meta = (ClampMin = "0"))
	float SpawnDistanceJitter = 320.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|2D")
	float SpawnZ = 44.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Spawning")
	bool bSpawningEnabled = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Boss", meta = (ClampMin = "1"))
	float BossSpawnInterval = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Boss")
	bool bBossSpawningEnabled = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Spawning")
	float ElapsedTime = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Spawning")
	float SpawnTimer = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Spawning")
	int32 KillCount = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Boss")
	float BossTimer = 10.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Spawning")
	TArray<TObjectPtr<AEnemyBase>> AliveEnemies;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Spawning")
	TObjectPtr<AAntonioCharacter> TargetPlayer;

private:
	UFUNCTION()
	void HandleEnemyDied(AEnemyBase* Enemy);

	void UpdateTargetPlayer();
	void UpdateBossSpawning(float DeltaSeconds);
	void GrantBossReward();
	int32 PickBossRewardCount() const;
	float GetCurrentSpawnInterval() const;
	ESurvivalEnemyType PickEnemyType() const;
	TSubclassOf<AEnemyBase> GetClassForType(ESurvivalEnemyType EnemyType) const;
	FVector PickSpawnLocation() const;
};
