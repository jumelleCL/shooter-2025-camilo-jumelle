#include "TPEnhancedComponent.h"
#include "EnhancedInputSubsystems.h"
#include "TPCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Actor.h"


void UTPEnhancedComponent::SetupInput(UInputMappingContext* MappingContext)
{
	if (!Move || !Look || !Shoot || !Recharge || !Zoom || !Change)
		return;

	BindAction(Move, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::MoveCharacter);
	BindAction(Look, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::LookCharacter);
	BindAction(Shoot, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::ShootWeapon);
	BindAction(Recharge, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::RechargeWeapon);
	BindAction(Zoom, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::ZoomIn);
	BindAction(Zoom, ETriggerEvent::Completed, this, &UTPEnhancedComponent::ZoomOut);
	BindAction(Change, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::ChangeGun);
	
}

void UTPEnhancedComponent::MoveCharacter(const FInputActionValue& Value)
{
		
	if (ATPCharacter* Character = Cast<ATPCharacter>(GetOwner()))
	{
		FVector2D Input = Value.Get<FVector2D>();
		Character->AddMovementInput(Character->GetActorForwardVector(), Input.Y);
		Character->AddMovementInput(Character->GetActorRightVector(), Input.X);
		// Para prints: 
		// if(GEngine)
		//  	GEngine->AddOnScreenDebugMessage(-1, 15.0f, FColor::Yellow, TEXT("Some debug message!"));	
		
	}
}
void UTPEnhancedComponent::LookCharacter(const FInputActionValue& Value)
{
	if (ATPCharacter* Character = Cast<ATPCharacter>(GetOwner()))
	{
		
		FVector2D Input = Value.Get<FVector2D>();
		Character->AddControllerYawInput(Input.X);

		float Delta = -Input.Y * Character->GetSensitivity();
		float NewPitch = FRotator::NormalizeAxis(Character->GetCurrentPitch() + Delta);
		NewPitch = FMath::Clamp(NewPitch, Character->GetMinPitch(), Character->GetMaxPitch());

		float AllowedDelta = NewPitch - Character->GetCurrentPitch(); 
		if (FMath::Abs(AllowedDelta) > KINDA_SMALL_NUMBER)
		{
			Character->AddControllerPitchInput(AllowedDelta);
			Character->SetCurrentPitch(NewPitch);
		}
	}
}

void UTPEnhancedComponent::ZoomIn(const FInputActionValue& Value)
{
	if (ATPCharacter* Character = Cast<ATPCharacter>(GetOwner()))
	{
		FVector NewLocation = Character->GetCameraLocation() + FVector(100, 50, 0);
		Character->GetCameraComponent()->SetRelativeLocation(NewLocation);
	}
}
void UTPEnhancedComponent::ZoomOut(const FInputActionValue& Value)
{
	if (ATPCharacter* Character = Cast<ATPCharacter>(GetOwner()))
	{
		Character->GetCameraComponent()->SetRelativeLocation(Character->GetCameraLocation());
	}
}
void UTPEnhancedComponent::ShootWeapon(const FInputActionValue& Value) {}
void UTPEnhancedComponent::RechargeWeapon(const FInputActionValue& Value) {}
void UTPEnhancedComponent::ChangeGun(const FInputActionValue& Value){}
