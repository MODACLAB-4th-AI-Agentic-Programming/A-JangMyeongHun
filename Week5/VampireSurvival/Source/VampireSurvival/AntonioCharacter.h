// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AntonioCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
class UWeaponManagerComponent;
class USurvivalLevelComponent;

UCLASS(Blueprintable)
class VAMPIRESURVIVAL_API AAntonioCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AAntonioCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Survival|Health")
	void ApplySurvivalDamage(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Survival|Health")
	void Heal(float Amount);

	UFUNCTION(BlueprintPure, Category = "Survival|Health")
	float GetHealthRatio() const;

	UFUNCTION(BlueprintPure, Category = "Survival|Movement")
	FVector GetLastMoveDirection() const { return LastMoveDirection; }

	UFUNCTION(BlueprintPure, Category = "Survival|Weapon")
	UWeaponManagerComponent* GetWeaponManager() const { return WeaponManager; }

	UFUNCTION(BlueprintPure, Category = "Survival|Level")
	USurvivalLevelComponent* GetLevelComponent() const { return LevelComponent; }

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Camera")
	TObjectPtr<UCameraComponent> TopDownCamera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Visual")
	TObjectPtr<UStaticMeshComponent> ProxyBody;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Weapon")
	TObjectPtr<UWeaponManagerComponent> WeaponManager;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Level")
	TObjectPtr<USurvivalLevelComponent> LevelComponent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Movement", meta = (ClampMin = "0"))
	float MoveSpeed = 600.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Survival|Health", meta = (ClampMin = "1"))
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Health")
	float Health = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Survival|Movement")
	FVector LastMoveDirection = FVector::ForwardVector;

private:
	FVector ReadKeyboardMoveInput() const;
};
