#pragma once

#include "InputActionValue.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPCharacter.generated.h"


class UCameraComponent;


UCLASS()
class SHOOTER_API AFPCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Components", meta=(AllowPrivateAccess="true"))
	USkeletalMeshComponent* FPMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Components", meta=(AllowPrivateAccess="true"))
	UCameraComponent* FPCameraComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="Input", meta=(AllowPrivateAccess="true"))
	class UFPEnhancedComponent* FPInputComponent;
	
	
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
	AFPCharacter();
	virtual void Tick(float DeltaTime) override;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	USkeletalMeshComponent* GetSkeletalMeshComponent() const { return FPMesh; }
	UCameraComponent* GetCameraComponent() const { return FPCameraComponent; }
	void Move(const FInputActionValue& Value);

protected:
	virtual void BeginPlay() override;

	//Variables
public:
	

};
