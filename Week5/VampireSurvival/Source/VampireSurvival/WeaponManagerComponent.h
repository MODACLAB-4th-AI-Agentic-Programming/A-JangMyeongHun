// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WeaponManagerComponent.generated.h"

class AAntonioCharacter;
class AAreaEffectBase;
class AEnemyBase;
class AProjectileBase;

UENUM(BlueprintType)
enum class ESurvivalWeaponId : uint8
{
	Whip UMETA(DisplayName = "Whip"),
	MagicWand UMETA(DisplayName = "Magic Wand"),
	Knife UMETA(DisplayName = "Knife"),
	Axe UMETA(DisplayName = "Axe"),
	Cross UMETA(DisplayName = "Cross"),
	KingBible UMETA(DisplayName = "King Bible"),
	FireWand UMETA(DisplayName = "Fire Wand"),
	Garlic UMETA(DisplayName = "Garlic"),
	SantaWater UMETA(DisplayName = "Santa Water"),
	Runetracer UMETA(DisplayName = "Runetracer")
};

USTRUCT(BlueprintType)
struct FSurvivalWeaponData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon")
	ESurvivalWeaponId Id = ESurvivalWeaponId::Whip;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon")
	FName DisplayName = TEXT("Whip");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "1"))
	int32 Level = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "1"))
	int32 MaxLevel = 8;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "0.01"))
	float Cooldown = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon")
	float Timer = 0.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "0"))
	float Damage = 11.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "1"))
	int32 Amount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "0"))
	float Area = 260.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "0"))
	float Width = 90.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "0"))
	float Duration = 0.24f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon", meta = (ClampMin = "0"))
	int32 ProjectileLimit = 24;
};

UCLASS(ClassGroup = (Survival), meta = (BlueprintSpawnableComponent))
class VAMPIRESURVIVAL_API UWeaponManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWeaponManagerComponent();

	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon")
	void AddDefaultWhip();

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon")
	bool LevelUpWeapon(ESurvivalWeaponId WeaponId);

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon")
	void GrantAllWeaponsForTesting();

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon|Testing")
	void SetGrantAllWeaponsOnBeginPlay(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon|Testing")
	void ResetToDefaultWhipOnly();

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon")
	TArray<FSurvivalWeaponData> GrantRandomWeaponRewards(int32 RewardCount);

	UFUNCTION(BlueprintCallable, Category = "Survival|Weapon")
	TArray<FSurvivalWeaponData> GetLevelUpRewardChoices(int32 ChoiceCount) const;

	UFUNCTION(BlueprintPure, Category = "Survival|Weapon")
	TArray<FSurvivalWeaponData> GetOwnedWeapons() const { return OwnedWeapons; }

	UFUNCTION(BlueprintPure, Category = "Survival|Weapon")
	bool HasWeapon(ESurvivalWeaponId WeaponId) const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon")
	TArray<FSurvivalWeaponData> OwnedWeapons;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon|Testing")
	bool bGrantAllWeaponsOnBeginPlay = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon|Testing")
	bool bResetWeaponsOnBeginPlay = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Whip")
	bool bDrawWhipDebug = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Whip", meta = (ClampMin = "0"))
	float WhipDebugLife = 0.08f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon")
	TSubclassOf<AProjectileBase> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Weapon")
	TSubclassOf<AAreaEffectBase> AreaEffectClass;

private:
	UPROPERTY()
	TObjectPtr<AAntonioCharacter> AntonioOwner;

	FSurvivalWeaponData MakeDefaultWeapon(ESurvivalWeaponId WeaponId) const;
	FSurvivalWeaponData* FindWeapon(ESurvivalWeaponId WeaponId);
	const FSurvivalWeaponData* FindWeapon(ESurvivalWeaponId WeaponId) const;
	TArray<ESurvivalWeaponId> GetRewardEligibleWeapons() const;
	void UpdateWeapon(FSurvivalWeaponData& Weapon, float DeltaTime);
	void FireWeapon(FSurvivalWeaponData& Weapon);
	void FireWhip(FSurvivalWeaponData& Weapon);
	void FireProjectileWeapon(FSurvivalWeaponData& Weapon);
	void FireGarlic(FSurvivalWeaponData& Weapon);
	void FireSantaWater(FSurvivalWeaponData& Weapon);
	void ApplyWhipHitBox(const FSurvivalWeaponData& Weapon, const FVector& Direction);
	void ApplyCircleDamage(float Radius, float Damage);
	AEnemyBase* FindNearestEnemy() const;
	AEnemyBase* FindRandomEnemy() const;
	AProjectileBase* SpawnProjectile(const FSurvivalWeaponData& Weapon, const FVector& Direction, float Speed, int32 Pierce, float Radius, float LifeTime, uint8 Behavior);
	void SpawnAreaEffect(const FVector& Location, float Radius, float Damage, float TickInterval, float LifeTime);
};
