// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "AreaEffectBase.generated.h"

class AAntonioCharacter;

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API AAreaEffectBase : public AActor
{
	GENERATED_BODY()

public:
	AAreaEffectBase();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Area")
	void InitializeArea(AAntonioCharacter* InOwner, float InRadius, float InDamage, float InTickInterval, float InLifeTime);

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Area", meta = (ClampMin = "0"))
	float Radius = 120.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Area", meta = (ClampMin = "0"))
	float Damage = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Area", meta = (ClampMin = "0.01"))
	float TickInterval = 0.35f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Area", meta = (ClampMin = "0"))
	float LifeTime = 2.0f;

private:
	UPROPERTY()
	TObjectPtr<AAntonioCharacter> OwningAntonio;

	float Age = 0.0f;
	float DamageTimer = 0.0f;

	void ApplyAreaDamage();
};
