// Copyright Epic Games, Inc. All Rights Reserved.

#include "SurvivalHUDWidget.h"

#include "AntonioCharacter.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"
#include "SpawnManager.h"
#include "SurvivalLevelComponent.h"
#include "WeaponManagerComponent.h"

namespace
{
void SetCanvasSlot(UWidget* Widget, const FVector2D& Position, const FVector2D& Size)
{
	if (!Widget)
	{
		return;
	}

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(Widget->Slot))
	{
		CanvasSlot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
		CanvasSlot->SetAlignment(FVector2D::ZeroVector);
		CanvasSlot->SetPosition(Position);
		CanvasSlot->SetSize(Size);
	}
}

void ApplyTextStyle(UTextBlock* TextBlock, int32 FontSize, const FLinearColor& Color)
{
	if (!TextBlock)
	{
		return;
	}

	FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Regular", FontSize);
	TextBlock->SetFont(Font);
	TextBlock->SetColorAndOpacity(FSlateColor(Color));
	TextBlock->SetAutoWrapText(false);
}
}

void USurvivalHUDWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	BuildHUDLayout();
	SyncDesignerWidgets();
}

void USurvivalHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	RefreshReferences();
	SyncDesignerWidgets();
}

float USurvivalHUDWidget::GetHealthPercent() const
{
	return CachedPlayer ? CachedPlayer->GetHealthRatio() : 0.78f;
}

float USurvivalHUDWidget::GetExpPercent() const
{
	if (CachedPlayer)
	{
		if (const USurvivalLevelComponent* LevelComponent = CachedPlayer->GetLevelComponent())
		{
			return LevelComponent->GetExpRatio();
		}
	}

	return 0.42f;
}

FText USurvivalHUDWidget::GetLevelExpText() const
{
	int32 Level = 1;
	int32 CurrentExp = 0;
	int32 NextExp = 10;
	if (CachedPlayer)
	{
		if (const USurvivalLevelComponent* LevelComponent = CachedPlayer->GetLevelComponent())
		{
			Level = LevelComponent->GetLevel();
			CurrentExp = LevelComponent->GetCurrentExp();
			NextExp = LevelComponent->GetNextExp();
		}
	}

	return FText::FromString(FString::Printf(TEXT("Lv.%d   EXP %d/%d"), Level, CurrentExp, NextExp));
}

FText USurvivalHUDWidget::GetRunStatusText() const
{
	const float ElapsedTime = CachedSpawnManager ? CachedSpawnManager->GetElapsedTime() : 0.0f;
	const int32 Minutes = FMath::FloorToInt(ElapsedTime / 60.0f);
	const int32 Seconds = FMath::FloorToInt(FMath::Fmod(ElapsedTime, 60.0f));
	const int32 Kills = CachedSpawnManager ? CachedSpawnManager->GetKillCount() : 0;
	const float BossTimer = CachedSpawnManager ? CachedSpawnManager->GetBossTimer() : 0.0f;

	return FText::FromString(FString::Printf(TEXT("Time %02d:%02d   Kills %d   Boss %.1fs"), Minutes, Seconds, Kills, FMath::Max(0.0f, BossTimer)));
}

FText USurvivalHUDWidget::GetWeaponsText() const
{
	return FText::FromString(FString::Printf(TEXT("Weapons: %s"), *BuildWeaponsString()));
}

FText USurvivalHUDWidget::GetWeaponLabelText() const
{
	return FText::FromString(TEXT("Weapon: Whip"));
}

void USurvivalHUDWidget::BuildHUDLayout()
{
	if (!WidgetTree)
	{
		return;
	}

	RootCanvas = Cast<UCanvasPanel>(WidgetTree->FindWidget(TEXT("RootCanvas")));
	HUDPanel = Cast<UBorder>(WidgetTree->FindWidget(TEXT("HUDPanel")));
	CharacterNameText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("CharacterNameText")));
	WeaponLabelText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("WeaponLabelText")));
	HPLabelText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("HPLabelText")));
	HPBar = Cast<UProgressBar>(WidgetTree->FindWidget(TEXT("HPBar")));
	EXPLabelText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("EXPLabelText")));
	EXPBar = Cast<UProgressBar>(WidgetTree->FindWidget(TEXT("EXPBar")));
	LevelText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("LevelText")));
	RunText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("RunText")));
	WeaponsText = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("WeaponsText")));
}

void USurvivalHUDWidget::SyncDesignerWidgets()
{
	if (HPBar)
	{
		HPBar->SetPercent(GetHealthPercent());
		HPBar->SetFillColorAndOpacity(HPColor);
	}
	if (EXPBar)
	{
		EXPBar->SetPercent(GetExpPercent());
		EXPBar->SetFillColorAndOpacity(EXPColor);
	}
	if (CharacterNameText)
	{
		CharacterNameText->SetText(FText::FromString(TEXT("Antonio Belpaese")));
		ApplyTextStyle(CharacterNameText, 22, TextColor);
	}
	if (WeaponLabelText)
	{
		WeaponLabelText->SetText(GetWeaponLabelText());
		ApplyTextStyle(WeaponLabelText, 16, TextColor);
	}
	if (HPLabelText)
	{
		HPLabelText->SetText(FText::FromString(TEXT("HP")));
		ApplyTextStyle(HPLabelText, 16, TextColor);
	}
	if (EXPLabelText)
	{
		EXPLabelText->SetText(FText::FromString(TEXT("EXP")));
		ApplyTextStyle(EXPLabelText, 16, TextColor);
	}
	if (LevelText)
	{
		LevelText->SetText(GetLevelExpText());
		ApplyTextStyle(LevelText, 15, TextColor);
	}
	if (RunText)
	{
		RunText->SetText(GetRunStatusText());
		ApplyTextStyle(RunText, 15, TextColor);
	}
	if (WeaponsText)
	{
		WeaponsText->SetText(GetWeaponsText());
		ApplyTextStyle(WeaponsText, 14, TextColor);
	}
}

FString USurvivalHUDWidget::BuildWeaponsString() const
{
	if (!CachedPlayer)
	{
		return TEXT("Whip");
	}

	const UWeaponManagerComponent* WeaponManager = CachedPlayer->GetWeaponManager();
	if (!WeaponManager)
	{
		return TEXT("Whip");
	}

	const TArray<FSurvivalWeaponData> Weapons = WeaponManager->GetOwnedWeapons();
	TArray<FString> Names;
	for (const FSurvivalWeaponData& Weapon : Weapons)
	{
		Names.Add(FString::Printf(TEXT("%s Lv.%d"), *Weapon.DisplayName.ToString(), Weapon.Level));
	}

	return Names.Num() > 0 ? FString::Join(Names, TEXT(", ")) : FString(TEXT("Whip"));
}

void USurvivalHUDWidget::RefreshReferences()
{
	if (!CachedPlayer || CachedPlayer->IsPendingKillPending())
	{
		CachedPlayer = Cast<AAntonioCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	}

	if (!CachedSpawnManager || CachedSpawnManager->IsPendingKillPending())
	{
		CachedSpawnManager = Cast<ASpawnManager>(UGameplayStatics::GetActorOfClass(this, ASpawnManager::StaticClass()));
	}
}
