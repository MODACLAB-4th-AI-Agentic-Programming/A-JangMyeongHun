// Copyright Epic Games, Inc. All Rights Reserved.

#include "SurvivalLevelComponent.h"

USurvivalLevelComponent::USurvivalLevelComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USurvivalLevelComponent::AddExp(int32 Amount)
{
	if (Amount <= 0)
	{
		return;
	}

	CurrentExp += Amount;

	while (CurrentExp >= GetNextExp())
	{
		const int32 RequiredExp = GetNextExp();
		CurrentExp -= RequiredExp;
		++Level;
		OnLevelUp.Broadcast(Level);
	}

	OnExpChanged.Broadcast(CurrentExp, GetNextExp());
}

int32 USurvivalLevelComponent::GetNextExp() const
{
	return 5 + Level * 5 + FMath::FloorToInt(Level * Level * 0.5f);
}

float USurvivalLevelComponent::GetExpRatio() const
{
	const int32 NextExp = GetNextExp();
	return NextExp > 0 ? static_cast<float>(CurrentExp) / static_cast<float>(NextExp) : 0.0f;
}
