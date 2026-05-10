// Copyright Epic Games, Inc. All Rights Reserved.

#include "SurvivalEditorUtility.h"

#if WITH_EDITOR
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "WidgetBlueprint.h"
#endif

namespace
{
#if WITH_EDITOR
void ConfigureSlot(UWidget* Widget, const FVector2D& Position, const FVector2D& Size)
{
	if (UCanvasPanelSlot* Slot = Widget ? Cast<UCanvasPanelSlot>(Widget->Slot) : nullptr)
	{
		Slot->SetAnchors(FAnchors(0.0f, 0.0f, 0.0f, 0.0f));
		Slot->SetAlignment(FVector2D::ZeroVector);
		Slot->SetPosition(Position);
		Slot->SetSize(Size);
	}
}

UTextBlock* AddText(UWidgetTree* Tree, UCanvasPanel* Root, const FName Name, const FString& Text, const FVector2D& Position, const FVector2D& Size, const int32 FontSize)
{
	UTextBlock* TextBlock = Tree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), Name);
	TextBlock->SetText(FText::FromString(Text));
	FSlateFontInfo Font = FCoreStyle::GetDefaultFontStyle("Regular", FontSize);
	TextBlock->SetFont(Font);
	TextBlock->SetColorAndOpacity(FSlateColor(FLinearColor(0.92f, 0.90f, 0.84f, 1.0f)));
	Root->AddChildToCanvas(TextBlock);
	ConfigureSlot(TextBlock, Position, Size);
	return TextBlock;
}

UProgressBar* AddProgressBar(UWidgetTree* Tree, UCanvasPanel* Root, const FName Name, const FVector2D& Position, const FVector2D& Size, const float Percent, const FLinearColor& Color)
{
	UProgressBar* ProgressBar = Tree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), Name);
	ProgressBar->SetPercent(Percent);
	ProgressBar->SetFillColorAndOpacity(Color);
	Root->AddChildToCanvas(ProgressBar);
	ConfigureSlot(ProgressBar, Position, Size);
	return ProgressBar;
}
#endif
}

bool USurvivalEditorUtility::BuildHUDDesignerLayout()
{
#if WITH_EDITOR
	UWidgetBlueprint* WidgetBlueprint = LoadObject<UWidgetBlueprint>(nullptr, TEXT("/Game/Survival/UI/WBP_HUD.WBP_HUD"));
	if (!WidgetBlueprint || !WidgetBlueprint->WidgetTree)
	{
		return false;
	}

	WidgetBlueprint->Modify();
	WidgetBlueprint->WidgetTree->Modify();

	UWidgetTree* Tree = WidgetBlueprint->WidgetTree;
	UCanvasPanel* RootCanvas = Tree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	Tree->RootWidget = RootCanvas;

	UBorder* Panel = Tree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("HUDPanel"));
	Panel->SetBrushColor(FLinearColor(0.015f, 0.012f, 0.020f, 0.82f));
	RootCanvas->AddChildToCanvas(Panel);
	ConfigureSlot(Panel, FVector2D(18.0f, 18.0f), FVector2D(610.0f, 220.0f));

	AddText(Tree, RootCanvas, TEXT("CharacterNameText"), TEXT("Antonio Belpaese"), FVector2D(34.0f, 30.0f), FVector2D(360.0f, 30.0f), 22);
	AddText(Tree, RootCanvas, TEXT("WeaponLabelText"), TEXT("Weapon: Whip"), FVector2D(34.0f, 60.0f), FVector2D(260.0f, 24.0f), 16);
	AddText(Tree, RootCanvas, TEXT("HPLabelText"), TEXT("HP"), FVector2D(34.0f, 92.0f), FVector2D(42.0f, 22.0f), 16);
	AddProgressBar(Tree, RootCanvas, TEXT("HPBar"), FVector2D(82.0f, 94.0f), FVector2D(320.0f, 18.0f), 0.78f, FLinearColor(0.86f, 0.06f, 0.10f, 1.0f));
	AddText(Tree, RootCanvas, TEXT("EXPLabelText"), TEXT("EXP"), FVector2D(34.0f, 122.0f), FVector2D(42.0f, 22.0f), 16);
	AddProgressBar(Tree, RootCanvas, TEXT("EXPBar"), FVector2D(82.0f, 124.0f), FVector2D(320.0f, 14.0f), 0.42f, FLinearColor(0.08f, 0.48f, 1.0f, 1.0f));
	AddText(Tree, RootCanvas, TEXT("LevelText"), TEXT("Lv.1   EXP 0/10"), FVector2D(34.0f, 148.0f), FVector2D(260.0f, 22.0f), 15);
	AddText(Tree, RootCanvas, TEXT("RunText"), TEXT("Time 00:00   Kills 0   Boss 10.0s"), FVector2D(34.0f, 172.0f), FVector2D(390.0f, 22.0f), 15);
	AddText(Tree, RootCanvas, TEXT("WeaponsText"), TEXT("Weapons: Whip Lv.1"), FVector2D(34.0f, 196.0f), FVector2D(560.0f, 22.0f), 14);

	FBlueprintEditorUtils::MarkBlueprintAsStructurallyModified(WidgetBlueprint);
	FKismetEditorUtilities::CompileBlueprint(WidgetBlueprint);
	WidgetBlueprint->MarkPackageDirty();
	return true;
#else
	return false;
#endif
}
