#include "FPCharacter.h"

#include "EnhancedInputSubsystems.h"
#include "FPEnhancedComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

class UEnhancedInputLocalPlayerSubsystem;

AFPCharacter::AFPCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	MinPitch = -5.f;
	MaxPitch = 5.f;
	CurrentPitch = 0.f;
	PitchSensitivity = 1.f;
	
	FPInputComponent = CreateDefaultSubobject<UFPEnhancedComponent>(TEXT("FPInputComponent"));

	GetCapsuleComponent()->InitCapsuleSize(55.0f, 97.0f);

	FPMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FPMesh"));
	FPMesh->SetupAttachment(GetMesh());
	FPMesh->SetOnlyOwnerSee(true);
	FPMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FPMesh->SetCollisionProfileName(FName("NoCollision"));

	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;


	FPCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FPCameraComponent"));
	FPCameraComponent->SetupAttachment(FPMesh, FName("head"));

	FPCameraComponent->SetRelativeLocationAndRotation(
		FVector(-2.8f, 5.89f, 200.f),
		FRotator(0, 90.f, -90.f));
	FPCameraComponent->bUsePawnControlRotation = true;
	FPCameraComponent->bEnableFirstPersonFieldOfView = true;
	FPCameraComponent->bEnableFirstPersonScale = true;
	FPCameraComponent->FieldOfView = 70.f;
	FPCameraComponent->FirstPersonScale = 0.6f;

	GetCapsuleComponent()->SetCapsuleSize(34.f, 96.0f);

	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
	GetCharacterMovement()->AirControl = 1.f;
}

void AFPCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentPitch = FRotator::NormalizeAxis(GetControlRotation().Pitch);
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

void AFPCharacter::Look(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	AddControllerYawInput(Input.X);

	float Delta = -Input.Y * PitchSensitivity;
	float NewPitch = FRotator::NormalizeAxis(CurrentPitch + Delta);
	NewPitch = FMath::Clamp(NewPitch, MinPitch, MaxPitch);

	float AllowedDelta = NewPitch - CurrentPitch;
	if (FMath::Abs(AllowedDelta) > KINDA_SMALL_NUMBER)
	{
		AddControllerPitchInput(AllowedDelta);
		CurrentPitch = NewPitch;
	}
}



void AFPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AFPCharacter::Move);
        EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AFPCharacter::Look);
	}
}


void AFPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AFPCharacter::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	AddMovementInput(GetActorForwardVector(), Input.Y);
	AddMovementInput(GetActorRightVector(), Input.X);
}