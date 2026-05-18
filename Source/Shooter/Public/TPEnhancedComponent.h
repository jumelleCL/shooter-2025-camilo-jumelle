// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "TPEnhancedComponent.generated.h"

UCLASS()
class SHOOTER_API UTPEnhancedComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	void SetupInput(class UInputMappingContext* MappingContext);

	UPROPERTY()
	class UInputAction* Move;

	UPROPERTY()
	class UInputAction* Shoot;

	UPROPERTY()
	class UInputAction* Recharge;

	UPROPERTY()
	class UInputAction* Zoom;
	
	UPROPERTY()
	class UInputAction* Change;

private:
	void MoveCharacter(const FInputActionValue& Value);
	void ShootWeapon(const FInputActionValue& Value);
	void RechargeWeapon(const FInputActionValue& Value);
	void ZoomIn(const FInputActionValue& Value);
	void ZoomOut(const FInputActionValue& Value);
	void ChangeGun(const FInputActionValue& Value);
};

