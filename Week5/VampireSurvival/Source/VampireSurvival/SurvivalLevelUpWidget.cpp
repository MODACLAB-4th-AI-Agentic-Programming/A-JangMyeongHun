// Copyright Epic Games, Inc. All Rights Reserved.

#include "SurvivalLevelUpWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/VerticalBoxSlot.h"
#include "InputCoreTypes.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

namespace
{
void ApplyLevelUpTextStyle(UTextBlock* TextBlock, int32 FontSize, const FLinearColor& Color)
{
	if (!TextBlock)
	{
		return;
	}

	TextBlock->SetFont(FCoreStyle::GetDefaultFontStyle("Regular", FontSize));
	TextBlock->SetColorAndOpacity(FSlateColor(Color));
	TextBlock->SetAutoWrapText(true);
}
}

TSharedRef<SWidget> USurvivalLevelUpWidget::RebuildWidget()
{
	SlateChoiceButtons.Reset();
	SlateChoiceTexts.Reset();

	return SNew(SBorder)
		.BorderBackgroundColor(PanelColor)
		.Padding(FMargin(24.0f))
		[
			SNew(SBox)
			.WidthOverride(560.0f)
			.HeightOverride(360.0f)
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot()
				.AutoHeight()
				.HAlign(HAlign_Center)
				.Padding(FMargin(0.0f, 0.0f, 0.0f, 18.0f))
				[
					SAssignNew(SlateHeaderText, STextBlock)
					.Text(HeaderText)
					.ColorAndOpacity(TextColor)
					.Font(FCoreStyle::GetDefaultFontStyle("Regular", 30))
				]
				+ SVerticalBox::Slot()
				.FillHeight(1.0f)
				.Padding(FMargin(0.0f, 6.0f))
				[
					BuildSlateChoiceButton(0)
				]
				+ SVerticalBox::Slot()
				.FillHeight(1.0f)
				.Padding(FMargin(0.0f, 6.0f))
				[
					BuildSlateChoiceButton(1)
				]
				+ SVerticalBox::Slot()
				.FillHeight(1.0f)
				.Padding(FMargin(0.0f, 6.0f))
				[
					BuildSlateChoiceButton(2)
				]
			]
		];
}

void USurvivalLevelUpWidget::NativeConstruct()
{
	Super::NativeConstruct();

	SetIsFocusable(true);
	BuildFallbackLayout();
	RefreshChoiceWidgets();
	SetKeyboardFocus();
}

FReply USurvivalLevelUpWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::One || Key == EKeys::NumPadOne)
	{
		SelectChoice(0);
		return FReply::Handled();
	}
	if (Key == EKeys::Two || Key == EKeys::NumPadTwo)
	{
		SelectChoice(1);
		return FReply::Handled();
	}
	if (Key == EKeys::Three || Key == EKeys::NumPadThree)
	{
		SelectChoice(2);
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

void USurvivalLevelUpWidget::SetChoices(const TArray<FSurvivalWeaponData>& WeaponChoices, bool bShowRecoverChoice)
{
	Choices.Reset();
	for (const FSurvivalWeaponData& Weapon : WeaponChoices)
	{
		FSurvivalLevelUpChoice Choice;
		Choice.WeaponId = Weapon.Id;
		const int32 PreviewLevel = Weapon.Level >= Weapon.MaxLevel ? Weapon.Level : Weapon.Level + 1;
		Choice.Title = FText::FromString(FString::Printf(TEXT("%s Lv.%d"), *Weapon.DisplayName.ToString(), PreviewLevel));
		Choice.Description = BuildWeaponDescription(Weapon);
		Choices.Add(Choice);
	}

	if (bShowRecoverChoice || Choices.Num() == 0)
	{
		FSurvivalLevelUpChoice RecoverChoice;
		RecoverChoice.bRecover = true;
		RecoverChoice.Title = FText::FromString(TEXT("Recover"));
		RecoverChoice.Description = FText::FromString(TEXT("Restore 30 HP."));
		Choices.Add(RecoverChoice);
	}

	RefreshChoiceWidgets();
}

void USurvivalLevelUpWidget::BuildFallbackLayout()
{
	if (!WidgetTree || HeaderTextBlock || ChoiceButtons.Num() > 0)
	{
		return;
	}

	HeaderTextBlock = Cast<UTextBlock>(WidgetTree->FindWidget(TEXT("LevelUpHeaderText")));
	for (int32 Index = 0; Index < 3; ++Index)
	{
		UButton* Button = Cast<UButton>(WidgetTree->FindWidget(*FString::Printf(TEXT("ChoiceButton%d"), Index + 1)));
		UTextBlock* ChoiceText = Cast<UTextBlock>(WidgetTree->FindWidget(*FString::Printf(TEXT("ChoiceText%d"), Index + 1)));
		if (Button && ChoiceText)
		{
			ChoiceButtons.Add(Button);
			ChoiceTexts.Add(ChoiceText);
		}
	}

	if (ChoiceButtons.Num() > 0)
	{
		if (ChoiceButtons.IsValidIndex(0))
		{
			ChoiceButtons[0]->OnClicked.RemoveDynamic(this, &USurvivalLevelUpWidget::HandleChoice1Clicked);
			ChoiceButtons[0]->OnClicked.AddDynamic(this, &USurvivalLevelUpWidget::HandleChoice1Clicked);
		}
		if (ChoiceButtons.IsValidIndex(1))
		{
			ChoiceButtons[1]->OnClicked.RemoveDynamic(this, &USurvivalLevelUpWidget::HandleChoice2Clicked);
			ChoiceButtons[1]->OnClicked.AddDynamic(this, &USurvivalLevelUpWidget::HandleChoice2Clicked);
		}
		if (ChoiceButtons.IsValidIndex(2))
		{
			ChoiceButtons[2]->OnClicked.RemoveDynamic(this, &USurvivalLevelUpWidget::HandleChoice3Clicked);
			ChoiceButtons[2]->OnClicked.AddDynamic(this, &USurvivalLevelUpWidget::HandleChoice3Clicked);
		}
		return;
	}

	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("LevelUpRootCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("LevelUpPanel"));
	Panel->SetBrushColor(PanelColor);
	RootCanvas->AddChild(Panel);
	if (UCanvasPanelSlot* PanelSlot = Cast<UCanvasPanelSlot>(Panel->Slot))
	{
		PanelSlot->SetAnchors(FAnchors(0.5f, 0.5f));
		PanelSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		PanelSlot->SetSize(FVector2D(560.0f, 360.0f));
		PanelSlot->SetPosition(FVector2D::ZeroVector);
	}

	UVerticalBox* Stack = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("LevelUpStack"));
	Panel->SetContent(Stack);

	HeaderTextBlock = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("LevelUpHeaderText"));
	HeaderTextBlock->SetText(HeaderText);
	ApplyLevelUpTextStyle(HeaderTextBlock, 30, TextColor);
	if (UVerticalBoxSlot* HeaderSlot = Stack->AddChildToVerticalBox(HeaderTextBlock))
	{
		HeaderSlot->SetPadding(FMargin(24.0f, 22.0f, 24.0f, 12.0f));
		HeaderSlot->SetHorizontalAlignment(HAlign_Center);
	}

	for (int32 Index = 0; Index < 3; ++Index)
	{
		UButton* Button = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), *FString::Printf(TEXT("ChoiceButton%d"), Index + 1));
		Button->SetBackgroundColor(ButtonColor);

		UTextBlock* ChoiceText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), *FString::Printf(TEXT("ChoiceText%d"), Index + 1));
		ApplyLevelUpTextStyle(ChoiceText, 18, TextColor);
		Button->SetContent(ChoiceText);

		if (UVerticalBoxSlot* ButtonSlot = Stack->AddChildToVerticalBox(Button))
		{
			ButtonSlot->SetPadding(FMargin(28.0f, 8.0f, 28.0f, 8.0f));
			ButtonSlot->SetSize(FSlateChildSize(ESlateSizeRule::Fill));
		}

		ChoiceButtons.Add(Button);
		ChoiceTexts.Add(ChoiceText);
	}

	if (ChoiceButtons.IsValidIndex(0))
	{
		ChoiceButtons[0]->OnClicked.AddDynamic(this, &USurvivalLevelUpWidget::HandleChoice1Clicked);
	}
	if (ChoiceButtons.IsValidIndex(1))
	{
		ChoiceButtons[1]->OnClicked.AddDynamic(this, &USurvivalLevelUpWidget::HandleChoice2Clicked);
	}
	if (ChoiceButtons.IsValidIndex(2))
	{
		ChoiceButtons[2]->OnClicked.AddDynamic(this, &USurvivalLevelUpWidget::HandleChoice3Clicked);
	}
}

void USurvivalLevelUpWidget::RefreshChoiceWidgets()
{
	if (HeaderTextBlock)
	{
		HeaderTextBlock->SetText(HeaderText);
	}

	for (int32 Index = 0; Index < ChoiceButtons.Num(); ++Index)
	{
		const bool bHasChoice = Choices.IsValidIndex(Index);
		if (ChoiceButtons[Index])
		{
			ChoiceButtons[Index]->SetVisibility(bHasChoice ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
			ChoiceButtons[Index]->SetIsEnabled(bHasChoice);
		}
		if (ChoiceTexts.IsValidIndex(Index) && ChoiceTexts[Index] && bHasChoice)
		{
			ChoiceTexts[Index]->SetText(BuildChoiceText(Choices[Index], Index));
		}
	}

	if (SlateHeaderText.IsValid())
	{
		SlateHeaderText->SetText(HeaderText);
	}

	for (int32 Index = 0; Index < SlateChoiceButtons.Num(); ++Index)
	{
		const bool bHasChoice = Choices.IsValidIndex(Index);
		if (SlateChoiceButtons[Index].IsValid())
		{
			SlateChoiceButtons[Index]->SetVisibility(bHasChoice ? EVisibility::Visible : EVisibility::Collapsed);
			SlateChoiceButtons[Index]->SetEnabled(bHasChoice);
		}
		if (SlateChoiceTexts.IsValidIndex(Index) && SlateChoiceTexts[Index].IsValid() && bHasChoice)
		{
			SlateChoiceTexts[Index]->SetText(BuildChoiceText(Choices[Index], Index));
		}
	}
}

void USurvivalLevelUpWidget::SelectChoice(int32 ChoiceIndex)
{
	if (!Choices.IsValidIndex(ChoiceIndex))
	{
		return;
	}

	OnChoiceSelected.Broadcast(ChoiceIndex);
}

FText USurvivalLevelUpWidget::BuildChoiceText(const FSurvivalLevelUpChoice& Choice, int32 ChoiceIndex) const
{
	return FText::FromString(FString::Printf(TEXT("%d. %s\n%s"), ChoiceIndex + 1, *Choice.Title.ToString(), *Choice.Description.ToString()));
}

FText USurvivalLevelUpWidget::BuildWeaponDescription(const FSurvivalWeaponData& Weapon)
{
	if (Weapon.Level <= 0)
	{
		return FText::FromString(TEXT("Unlock a new weapon."));
	}

	if (Weapon.Level >= Weapon.MaxLevel)
	{
		return FText::FromString(TEXT("Already at max level."));
	}

	return FText::FromString(FString::Printf(TEXT("Upgrade damage %.0f, amount %d, cooldown %.2fs."), Weapon.Damage, Weapon.Amount, Weapon.Cooldown));
}

TSharedRef<SWidget> USurvivalLevelUpWidget::BuildSlateChoiceButton(int32 ChoiceIndex)
{
	TSharedPtr<STextBlock> ChoiceText;
	TSharedPtr<SButton> ChoiceButton;

	SAssignNew(ChoiceButton, SButton)
		.ButtonColorAndOpacity(ButtonColor)
		.ContentPadding(FMargin(18.0f, 12.0f))
		.OnClicked_Lambda([this, ChoiceIndex]()
		{
			SelectChoice(ChoiceIndex);
			return FReply::Handled();
		})
		[
			SAssignNew(ChoiceText, STextBlock)
			.Text(Choices.IsValidIndex(ChoiceIndex) ? BuildChoiceText(Choices[ChoiceIndex], ChoiceIndex) : FText::GetEmpty())
			.ColorAndOpacity(TextColor)
			.Font(FCoreStyle::GetDefaultFontStyle("Regular", 18))
			.AutoWrapText(true)
		];

	const bool bHasChoice = Choices.IsValidIndex(ChoiceIndex);
	ChoiceButton->SetVisibility(bHasChoice ? EVisibility::Visible : EVisibility::Collapsed);
	ChoiceButton->SetEnabled(bHasChoice);

	SlateChoiceButtons.Add(ChoiceButton);
	SlateChoiceTexts.Add(ChoiceText);

	return ChoiceButton.ToSharedRef();
}

void USurvivalLevelUpWidget::HandleChoice1Clicked()
{
	SelectChoice(0);
}

void USurvivalLevelUpWidget::HandleChoice2Clicked()
{
	SelectChoice(1);
}

void USurvivalLevelUpWidget::HandleChoice3Clicked()
{
	SelectChoice(2);
}
