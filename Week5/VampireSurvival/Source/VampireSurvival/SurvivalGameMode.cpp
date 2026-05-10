// Copyright Epic Games, Inc. All Rights Reserved.

#include "SurvivalGameMode.h"

#include "AntonioCharacter.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "SurvivalLevelComponent.h"
#include "SurvivalLevelUpWidget.h"
#include "UObject/ConstructorHelpers.h"
#include "WeaponManagerComponent.h"

ASurvivalGameMode::ASurvivalGameMode()
{
	DefaultPawnClass = AAntonioCharacter::StaticClass();

	static ConstructorHelpers::FClassFinder<APawn> AntonioPawnFinder(TEXT("/Game/Survival/Characters/BP_AntonioCharacter"));
	if (AntonioPawnFinder.Succeeded())
	{
		DefaultPawnClass = AntonioPawnFinder.Class;
	}

	static ConstructorHelpers::FClassFinder<UUserWidget> HUDWidgetFinder(TEXT("/Game/Survival/UI/WBP_HUD"));
	if (HUDWidgetFinder.Succeeded())
	{
		HUDWidgetClass = HUDWidgetFinder.Class;
	}

	LevelUpWidgetClass = USurvivalLevelUpWidget::StaticClass();
	static ConstructorHelpers::FClassFinder<USurvivalLevelUpWidget> LevelUpWidgetFinder(TEXT("/Game/Survival/UI/WBP_LevelUpSelect"));
	if (LevelUpWidgetFinder.Succeeded())
	{
		LevelUpWidgetClass = LevelUpWidgetFinder.Class;
	}
}

void ASurvivalGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (HUDWidgetClass && !HUDWidget)
	{
		HUDWidget = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}

	GetWorldTimerManager().SetTimerForNextTick(this, &ASurvivalGameMode::BindPlayerLevelEvents);
}

void ASurvivalGameMode::BindPlayerLevelEvents()
{
	CachedPlayer = Cast<AAntonioCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	if (!CachedPlayer)
	{
		GetWorldTimerManager().SetTimerForNextTick(this, &ASurvivalGameMode::BindPlayerLevelEvents);
		return;
	}

	if (USurvivalLevelComponent* LevelComponent = CachedPlayer->GetLevelComponent())
	{
		LevelComponent->OnLevelUp.RemoveDynamic(this, &ASurvivalGameMode::HandlePlayerLevelUp);
		LevelComponent->OnLevelUp.AddDynamic(this, &ASurvivalGameMode::HandlePlayerLevelUp);
	}
}

void ASurvivalGameMode::HandlePlayerLevelUp(int32 NewLevel)
{
	++PendingLevelUps;
	ShowNextLevelUpChoice();
}

void ASurvivalGameMode::ShowNextLevelUpChoice()
{
	if (PendingLevelUps <= 0 || LevelUpWidget)
	{
		return;
	}

	if (!CachedPlayer || CachedPlayer->IsPendingKillPending())
	{
		CachedPlayer = Cast<AAntonioCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
	}

	UWeaponManagerComponent* WeaponManager = CachedPlayer ? CachedPlayer->GetWeaponManager() : nullptr;
	if (!WeaponManager)
	{
		FinishLevelUpChoice();
		return;
	}

	TArray<FSurvivalWeaponData> Choices = WeaponManager->GetLevelUpRewardChoices(LevelUpChoiceCount);
	const bool bShowRecoverChoice = Choices.Num() == 0;

	TSubclassOf<USurvivalLevelUpWidget> WidgetClass = LevelUpWidgetClass;
	if (!WidgetClass)
	{
		WidgetClass = USurvivalLevelUpWidget::StaticClass();
	}

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	LevelUpWidget = PlayerController ? CreateWidget<USurvivalLevelUpWidget>(PlayerController, WidgetClass) : CreateWidget<USurvivalLevelUpWidget>(GetWorld(), WidgetClass);
	if (!LevelUpWidget)
	{
		FinishLevelUpChoice();
		return;
	}

	LevelUpWidget->SetChoices(Choices, bShowRecoverChoice);
	LevelUpWidget->OnChoiceSelected.AddDynamic(this, &ASurvivalGameMode::HandleLevelUpChoiceSelected);
	if (!LevelUpWidget->AddToPlayerScreen(20))
	{
		LevelUpWidget->AddToViewport(20);
	}
	SetLevelUpInputMode(true);
}

void ASurvivalGameMode::HandleLevelUpChoiceSelected(int32 ChoiceIndex)
{
	if (!LevelUpWidget || !CachedPlayer)
	{
		FinishLevelUpChoice();
		return;
	}

	const TArray<FSurvivalLevelUpChoice>& Choices = LevelUpWidget->GetChoices();
	if (!Choices.IsValidIndex(ChoiceIndex))
	{
		return;
	}

	const FSurvivalLevelUpChoice& Choice = Choices[ChoiceIndex];
	if (Choice.bRecover)
	{
		CachedPlayer->Heal(RecoverChoiceHealAmount);
	}
	else if (UWeaponManagerComponent* WeaponManager = CachedPlayer->GetWeaponManager())
	{
		WeaponManager->LevelUpWeapon(Choice.WeaponId);
	}

	FinishLevelUpChoice();
}

void ASurvivalGameMode::FinishLevelUpChoice()
{
	if (LevelUpWidget)
	{
		LevelUpWidget->OnChoiceSelected.RemoveDynamic(this, &ASurvivalGameMode::HandleLevelUpChoiceSelected);
		LevelUpWidget->RemoveFromParent();
		LevelUpWidget = nullptr;
	}

	PendingLevelUps = FMath::Max(0, PendingLevelUps - 1);
	if (PendingLevelUps > 0)
	{
		ShowNextLevelUpChoice();
		return;
	}

	SetLevelUpInputMode(false);
}

void ASurvivalGameMode::SetLevelUpInputMode(bool bChoosing)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (!PlayerController)
	{
		return;
	}

	PlayerController->SetPause(bChoosing);
	PlayerController->bShowMouseCursor = bChoosing;

	if (bChoosing)
	{
		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(LevelUpWidget ? LevelUpWidget->TakeWidget() : TSharedPtr<SWidget>());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PlayerController->SetInputMode(InputMode);
	}
	else
	{
		PlayerController->SetInputMode(FInputModeGameOnly());
	}
}
