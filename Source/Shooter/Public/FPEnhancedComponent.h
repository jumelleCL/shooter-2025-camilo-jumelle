// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "FPEnhancedComponent.generated.h"

UCLASS()
class SHOOTER_API UFPEnhancedComponent : public UEnhancedInputComponent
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

private:
	void MoveCharacter(const FInputActionValue& Value);
	void ShootWeapon(const FInputActionValue& Value);
	void RechargeWeapon(const FInputActionValue& Value);
	void ZoomIn(const FInputActionValue& Value);
};

