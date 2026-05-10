// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExperienceGem.generated.h"

class AAntonioCharacter;
class USphereComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API AExperienceGem : public AActor
{
	GENERATED_BODY()

public:
	AExperienceGem();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Experience")
	void SetExpValue(int32 NewExpValue);

	UFUNCTION(BlueprintPure, Category = "Survival|Experience")
	int32 GetExpValue() const { return ExpValue; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Collision")
	TObjectPtr<USphereComponent> PickupSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Visual")
	TObjectPtr<UStaticMeshComponent> ProxyBody;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Experience", meta = (ClampMin = "1"))
	int32 ExpValue = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Experience", meta = (ClampMin = "0"))
	float PickupRadius = 36.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Experience", meta = (ClampMin = "0"))
	float MagnetRadius = 240.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Experience", meta = (ClampMin = "0"))
	float MagnetSpeed = 760.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|2D")
	float FixedZ = 26.0f;

private:
	UPROPERTY()
	TObjectPtr<AAntonioCharacter> TargetPlayer;

	void UpdateTargetPlayer();
	void TryCollect();
};
