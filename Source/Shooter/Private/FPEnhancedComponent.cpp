// Fill out your copyright notice in the Description page of Project Settings.


#include "FPEnhancedComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Actor.h"

void UFPEnhancedComponent::SetupInput(UInputMappingContext* MappingContext)
{
	if (!Move || !Shoot || !Recharge || !Zoom) return;

	BindAction(Move, ETriggerEvent::Triggered, this, &UFPEnhancedComponent::MoveCharacter);
	BindAction(Shoot, ETriggerEvent::Triggered, this, &UFPEnhancedComponent::ShootWeapon);
	BindAction(Recharge, ETriggerEvent::Triggered, this, &UFPEnhancedComponent::RechargeWeapon);
	BindAction(Zoom, ETriggerEvent::Triggered, this, &UFPEnhancedComponent::ZoomIn);
}

void UFPEnhancedComponent::MoveCharacter(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	if (AActor* Owner = GetOwner())
	{
		Owner->AddActorWorldOffset(FVector(Input.X, Input.Y, 0.f));
	}
}

void UFPEnhancedComponent::ShootWeapon(const FInputActionValue& Value) {}
void UFPEnhancedComponent::RechargeWeapon(const FInputActionValue& Value) {}
void UFPEnhancedComponent::ZoomIn(const FInputActionValue& Value) {}
