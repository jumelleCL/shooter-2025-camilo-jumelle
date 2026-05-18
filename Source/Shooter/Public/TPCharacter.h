#pragma once

#include "InputActionValue.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/SpringArmComponent.h"
#include "TPCharacter.generated.h"


class UCameraComponent;


UCLASS()
class SHOOTER_API ATPCharacter : public ACharacter
{
	GENERATED_BODY()
	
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
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	float MinPitch;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	float MaxPitch;
	
	float CurrentPitch;

	float PitchSensitivity;


	
	//Functions
public:
	ATPCharacter();
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UCameraComponent* GetCameraComponent() const { return FPCameraComponent; }
	void Move(const FInputActionValue& Value);

protected:
	virtual void BeginPlay() override;

	//Variables
public:
	

};
