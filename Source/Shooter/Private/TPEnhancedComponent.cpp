// Fill out your copyright notice in the Description page of Project Settings.


#include "TPEnhancedComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Actor.h"

void UTPEnhancedComponent::SetupInput(UInputMappingContext* MappingContext)
{
	if (!Move || !Shoot || !Recharge || !Zoom) return;

	BindAction(Move, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::MoveCharacter);
	BindAction(Shoot, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::ShootWeapon);
	BindAction(Recharge, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::RechargeWeapon);
	BindAction(Zoom, ETriggerEvent::Triggered, this, &UTPEnhancedComponent::ZoomIn);
}

void UTPEnhancedComponent::MoveCharacter(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	if (AActor* Owner = GetOwner())
	{
		Owner->AddActorWorldOffset(FVector(Input.X, Input.Y, 0.f));
	}
}

void UTPEnhancedComponent::ShootWeapon(const FInputActionValue& Value) {}
void UTPEnhancedComponent::RechargeWeapon(const FInputActionValue& Value) {}
void UTPEnhancedComponent::ZoomIn(const FInputActionValue& Value) {}
void UTPEnhancedComponent::ZoomOut(const FInputActionValue& Value) {}
void UTPEnhancedComponent::ChangeGun(const FInputActionValue& Value){}
