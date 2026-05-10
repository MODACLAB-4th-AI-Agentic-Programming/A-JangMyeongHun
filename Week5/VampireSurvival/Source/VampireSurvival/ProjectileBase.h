// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponManagerComponent.h"
#include "ProjectileBase.generated.h"

class AAntonioCharacter;
class AEnemyBase;
class USphereComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class ESurvivalProjectileBehavior : uint8
{
	Straight UMETA(DisplayName = "Straight"),
	AxeArc UMETA(DisplayName = "Axe Arc"),
	Boomerang UMETA(DisplayName = "Boomerang"),
	Orbit UMETA(DisplayName = "Orbit"),
	Runetracer UMETA(DisplayName = "Runetracer")
};

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API AProjectileBase : public AActor
{
	GENERATED_BODY()

public:
	AProjectileBase();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Projectile")
	void InitializeProjectile(AAntonioCharacter* InOwner, ESurvivalWeaponId InWeaponId, ESurvivalProjectileBehavior InBehavior,
		FVector InVelocity, float InDamage, int32 InPierce, float InLifeTime, float InRadius, float InArea = 0.0f);

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Collision")
	TObjectPtr<USphereComponent> HitSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Visual")
	TObjectPtr<UStaticMeshComponent> ProxyBody;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile")
	ESurvivalWeaponId WeaponId = ESurvivalWeaponId::Knife;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile")
	ESurvivalProjectileBehavior Behavior = ESurvivalProjectileBehavior::Straight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile")
	FVector Velocity = FVector::ZeroVector;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile", meta = (ClampMin = "0"))
	float Damage = 8.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile")
	int32 Pierce = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile", meta = (ClampMin = "0"))
	float LifeTime = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile", meta = (ClampMin = "0"))
	float Radius = 18.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile", meta = (ClampMin = "0"))
	float Area = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Projectile")
	float FixedZ = 48.0f;

private:
	UPROPERTY()
	TObjectPtr<AAntonioCharacter> OwningAntonio;

	TSet<AEnemyBase*> HitEnemies;

	float Age = 0.0f;
	float OrbitAngle = 0.0f;
	FVector StartVelocity = FVector::ZeroVector;

	void UpdateMovement(float DeltaSeconds);
	void DamageOverlappingEnemies();
};
