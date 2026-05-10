// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SurvivalLevelComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FSurvivalExpChangedSignature, int32, CurrentExp, int32, NextExp);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSurvivalLevelUpSignature, int32, NewLevel);

UCLASS(ClassGroup = (Survival), meta = (BlueprintSpawnableComponent))
class VAMPIRESURVIVAL_API USurvivalLevelComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USurvivalLevelComponent();

	UFUNCTION(BlueprintCallable, Category = "Survival|Level")
	void AddExp(int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Survival|Level")
	int32 GetLevel() const { return Level; }

	UFUNCTION(BlueprintPure, Category = "Survival|Level")
	int32 GetCurrentExp() const { return CurrentExp; }

	UFUNCTION(BlueprintPure, Category = "Survival|Level")
	int32 GetNextExp() const;

	UFUNCTION(BlueprintPure, Category = "Survival|Level")
	float GetExpRatio() const;

	UPROPERTY(BlueprintAssignable, Category = "Survival|Level")
	FSurvivalExpChangedSignature OnExpChanged;

	UPROPERTY(BlueprintAssignable, Category = "Survival|Level")
	FSurvivalLevelUpSignature OnLevelUp;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Survival|Level", meta = (ClampMin = "1"))
	int32 Level = 1;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Level")
	int32 CurrentExp = 0;
};
