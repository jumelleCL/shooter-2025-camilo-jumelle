// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "InputMappingContext.h" 
#include "TPEnhancedComponent.generated.h"

UCLASS()
class SHOOTER_API UTPEnhancedComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	void SetupInput(UInputMappingContext* MappingContext);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	class UInputAction* Move;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	class UInputAction* Look;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	class UInputAction* Shoot;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	class UInputAction* Recharge;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	class UInputAction* Zoom;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Input")
	class UInputAction* Change;

private:
	void MoveCharacter(const FInputActionValue& Value);
	void LookCharacter(const FInputActionValue& Value);
	void ShootWeapon(const FInputActionValue& Value);
	void RechargeWeapon(const FInputActionValue& Value);
	void ZoomIn(const FInputActionValue& Value);
	void ZoomOut(const FInputActionValue& Value);
	void ChangeGun(const FInputActionValue& Value);
};

