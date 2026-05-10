// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EnemyBase.generated.h"

class AAntonioCharacter;
class AExperienceGem;
class USphereComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class ESurvivalEnemyType : uint8
{
	Ghoul UMETA(DisplayName = "Ghoul"),
	Bat UMETA(DisplayName = "Bat"),
	Skull UMETA(DisplayName = "Skull")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSurvivalEnemyDiedSignature, AEnemyBase*, Enemy);

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API AEnemyBase : public AActor
{
	GENERATED_BODY()

public:
	AEnemyBase();

	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Enemy")
	void InitializeEnemy(ESurvivalEnemyType NewEnemyType, float ElapsedTime, bool bAsBoss = false);

	UFUNCTION(BlueprintCallable, Category = "Survival|Enemy")
	void ApplyEnemyDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Survival|Enemy")
	void Die();

	UFUNCTION(BlueprintPure, Category = "Survival|Enemy")
	float GetHealthRatio() const;

	UFUNCTION(BlueprintPure, Category = "Survival|Enemy")
	bool IsDead() const { return bDead; }

	UFUNCTION(BlueprintPure, Category = "Survival|Enemy")
	bool IsBoss() const { return bBoss; }

	UFUNCTION(BlueprintPure, Category = "Survival|Enemy")
	int32 GetExpValue() const { return ExpValue; }

	UPROPERTY(BlueprintAssignable, Category = "Survival|Enemy")
	FSurvivalEnemyDiedSignature OnEnemyDied;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Collision")
	TObjectPtr<USphereComponent> CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Visual")
	TObjectPtr<UStaticMeshComponent> ProxyBody;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy")
	ESurvivalEnemyType EnemyType = ESurvivalEnemyType::Ghoul;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy", meta = (ClampMin = "1"))
	float MaxHealth = 10.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Enemy")
	float Health = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy", meta = (ClampMin = "0"))
	float MoveSpeed = 220.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy", meta = (ClampMin = "0"))
	float TouchDamagePerSecond = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy", meta = (ClampMin = "0"))
	int32 ExpValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy")
	TSubclassOf<AExperienceGem> ExperienceGemClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy", meta = (ClampMin = "0.1"))
	float VisualScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Enemy")
	bool bBoss = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Enemy")
	bool bDead = false;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Enemy")
	float HitFlashTimer = 0.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Enemy")
	TObjectPtr<AAntonioCharacter> TargetPlayer;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|2D")
	float FixedZ = 44.0f;

private:
	void ApplyTypeStats(float ElapsedTime);
	void UpdateTargetPlayer();
	void MoveTowardPlayer(float DeltaSeconds);
	void DropExperienceGem();
};
