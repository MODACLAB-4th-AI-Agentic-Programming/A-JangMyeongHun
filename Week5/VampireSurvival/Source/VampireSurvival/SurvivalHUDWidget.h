// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "SurvivalHUDWidget.generated.h"

class AAntonioCharacter;
class ASpawnManager;
class UBorder;
class UCanvasPanel;
class UProgressBar;
class UTextBlock;

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API USurvivalHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativePreConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UFUNCTION(BlueprintPure, Category = "Survival|HUD")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintPure, Category = "Survival|HUD")
	float GetExpPercent() const;

	UFUNCTION(BlueprintPure, Category = "Survival|HUD")
	FText GetLevelExpText() const;

	UFUNCTION(BlueprintPure, Category = "Survival|HUD")
	FText GetRunStatusText() const;

	UFUNCTION(BlueprintPure, Category = "Survival|HUD")
	FText GetWeaponsText() const;

	UFUNCTION(BlueprintPure, Category = "Survival|HUD")
	FText GetWeaponLabelText() const;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|HUD")
	FLinearColor PanelColor = FLinearColor(0.015f, 0.012f, 0.02f, 0.82f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|HUD")
	FLinearColor TextColor = FLinearColor(0.92f, 0.9f, 0.84f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|HUD")
	FLinearColor HPColor = FLinearColor(0.85f, 0.1f, 0.14f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|HUD")
	FLinearColor EXPColor = FLinearColor(0.1f, 0.55f, 1.0f, 1.0f);

private:
	UPROPERTY()
	TObjectPtr<AAntonioCharacter> CachedPlayer;

	UPROPERTY()
	TObjectPtr<ASpawnManager> CachedSpawnManager;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UCanvasPanel> RootCanvas;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UBorder> HUDPanel;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> CharacterNameText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> WeaponLabelText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> HPLabelText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> HPBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> EXPLabelText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> EXPBar;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> LevelText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> RunText;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> WeaponsText;

	void BuildHUDLayout();
	void SyncDesignerWidgets();
	void RefreshReferences();
	FString BuildWeaponsString() const;
};
