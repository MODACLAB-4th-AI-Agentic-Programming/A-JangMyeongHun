// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WeaponManagerComponent.h"
#include "SurvivalLevelUpWidget.generated.h"

class UButton;
class UTextBlock;
class UVerticalBox;

USTRUCT(BlueprintType)
struct FSurvivalLevelUpChoice
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category = "Survival|LevelUp")
	ESurvivalWeaponId WeaponId = ESurvivalWeaponId::Whip;

	UPROPERTY(BlueprintReadOnly, Category = "Survival|LevelUp")
	FText Title;

	UPROPERTY(BlueprintReadOnly, Category = "Survival|LevelUp")
	FText Description;

	UPROPERTY(BlueprintReadOnly, Category = "Survival|LevelUp")
	bool bRecover = false;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSurvivalLevelUpChoiceSelectedSignature, int32, ChoiceIndex);

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API USurvivalLevelUpWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	UFUNCTION(BlueprintCallable, Category = "Survival|LevelUp")
	void SetChoices(const TArray<FSurvivalWeaponData>& WeaponChoices, bool bShowRecoverChoice);

	UFUNCTION(BlueprintPure, Category = "Survival|LevelUp")
	const TArray<FSurvivalLevelUpChoice>& GetChoices() const { return Choices; }

	UPROPERTY(BlueprintAssignable, Category = "Survival|LevelUp")
	FSurvivalLevelUpChoiceSelectedSignature OnChoiceSelected;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|LevelUp")
	FText HeaderText = FText::FromString(TEXT("Level Up"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|LevelUp")
	FLinearColor PanelColor = FLinearColor(0.015f, 0.012f, 0.02f, 0.96f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|LevelUp")
	FLinearColor TextColor = FLinearColor(0.94f, 0.91f, 0.82f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|LevelUp")
	FLinearColor ButtonColor = FLinearColor(0.12f, 0.14f, 0.18f, 1.0f);

private:
	UPROPERTY()
	TArray<FSurvivalLevelUpChoice> Choices;

	UPROPERTY()
	TArray<TObjectPtr<UButton>> ChoiceButtons;

	UPROPERTY()
	TArray<TObjectPtr<UTextBlock>> ChoiceTexts;

	UPROPERTY()
	TObjectPtr<UTextBlock> HeaderTextBlock;

	TArray<TSharedPtr<class SButton>> SlateChoiceButtons;
	TArray<TSharedPtr<class STextBlock>> SlateChoiceTexts;
	TSharedPtr<class STextBlock> SlateHeaderText;

	void BuildFallbackLayout();
	void RefreshChoiceWidgets();
	void SelectChoice(int32 ChoiceIndex);
	FText BuildChoiceText(const FSurvivalLevelUpChoice& Choice, int32 ChoiceIndex) const;
	static FText BuildWeaponDescription(const FSurvivalWeaponData& Weapon);
	TSharedRef<SWidget> BuildSlateChoiceButton(int32 ChoiceIndex);

	UFUNCTION()
	void HandleChoice1Clicked();

	UFUNCTION()
	void HandleChoice2Clicked();

	UFUNCTION()
	void HandleChoice3Clicked();
};
