// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "FPCharacter.generated.h"

UCLASS()
class AFPCharacter : public ACharacter
{
	GENERATED_BODY()
	

public:	
	//Variables
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Components", meta=(AllowPrivateAccess="true"))
	USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Components", meta=(AllowPrivateAccess="true"))
	UCameraComponent* FPCameraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	class UTPEnhancedComponent* FPInputComponent;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	class UInputMappingContext* MyMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	class UInputAction* IA_Move;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	class UInputAction* IA_Look;
	
	void Look(const FInputActionValue& Value);

	float PitchSensitivity;
	
	FVector CameraLocation;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
public:
	// Sets default values for this character's properties
	AFPCharacter();
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UCameraComponent* GetCameraComponent() const { return FPCameraComponent; }
	void Move(const FInputActionValue& Value);


	

};
