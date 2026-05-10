// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SurvivalEditorUtility.generated.h"

UCLASS()
class VAMPIRESURVIVAL_API USurvivalEditorUtility : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	UFUNCTION(CallInEditor, BlueprintCallable, Category = "Survival|Editor")
	static bool BuildHUDDesignerLayout();
};
