// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "SurvivalGameMode.generated.h"

class UUserWidget;
class AAntonioCharacter;
class USurvivalLevelUpWidget;

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API ASurvivalGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ASurvivalGameMode();

	virtual void BeginPlay() override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|UI")
	TSubclassOf<USurvivalLevelUpWidget> LevelUpWidgetClass;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|UI")
	TObjectPtr<UUserWidget> HUDWidget;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|UI")
	TObjectPtr<USurvivalLevelUpWidget> LevelUpWidget;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|LevelUp", meta = (ClampMin = "1", ClampMax = "3"))
	int32 LevelUpChoiceCount = 3;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|LevelUp", meta = (ClampMin = "0"))
	float RecoverChoiceHealAmount = 30.0f;

private:
	UPROPERTY()
	TObjectPtr<AAntonioCharacter> CachedPlayer;

	int32 PendingLevelUps = 0;

	void BindPlayerLevelEvents();
	void ShowNextLevelUpChoice();
	void FinishLevelUpChoice();
	void SetLevelUpInputMode(bool bChoosing);

	UFUNCTION()
	void HandlePlayerLevelUp(int32 NewLevel);

	UFUNCTION()
	void HandleLevelUpChoiceSelected(int32 ChoiceIndex);
};
