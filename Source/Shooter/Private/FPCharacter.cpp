// Fill out your copyright notice in the Description page of Project Settings.


#include "FPCharacter.h"

#include "EnhancedInputSubsystems.h"
#include "TPController.h"
#include "TPEnhancedComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

// Sets default values
AFPCharacter::AFPCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	PitchSensitivity = 1.f;
	
	FPInputComponent = CreateDefaultSubobject<UTPEnhancedComponent>(TEXT("FPEnhancedComponent"));
	
	GetCapsuleComponent()->InitCapsuleSize(55.0f,  97.0f);
	
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->SetVisibility(false);
	GetMesh()->SetHiddenInGame(false);
	
	GetMesh()->SetupAttachment(RootComponent);
	GetMesh()->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	GetMesh()->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	GetCapsuleComponent()->SetCapsuleSize(34.f,  96.f);
	
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
	GetCharacterMovement()->AirControl = 1.f;
	
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetCapsuleComponent());
	CameraBoom->TargetArmLength = 300.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->ProbeChannel = ECC_Camera;
	
	
	FPCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	FPCameraComponent->SetupAttachment(CameraBoom);
	FPCameraComponent->bUsePawnControlRotation = false;
	
	
	FPCameraComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 140.0f));
	FPCameraComponent->SetRelativeRotation(FRotator(-20.0f, 0.0f, 0.0f));
	
}

void AFPCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	CameraLocation = GetCameraComponent()->GetRelativeLocation();
	
	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (MyMappingContext)
		{
			UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer());
			if (Subsystem)
			{
				Subsystem->AddMappingContext(MyMappingContext, 0);
			}
		}
	}
	
}


void AFPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	InputComponent = FPInputComponent;
	
	if (ATPController* PC = Cast<ATPController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (MyMappingContext)
			{
				Subsystem->AddMappingContext(MyMappingContext, 0);
			}
		}

		if (FPInputComponent)
		{
			FPInputComponent->SetupInput(MyMappingContext);
		}
		
	}

}

