#include "TPCharacter.h"

#include "EnhancedInputSubsystems.h"
#include "TPEnhancedComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

class UEnhancedInputLocalPlayerSubsystem;

ATPCharacter::ATPCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	MinPitch = -5.f;
	MaxPitch = 5.f;
	CurrentPitch = 0.f;
	PitchSensitivity = 1.f;
	
	FPInputComponent = CreateDefaultSubobject<UTPEnhancedComponent>(TEXT("FPInputComponent"));

	GetCapsuleComponent()->InitCapsuleSize(55.0f, 97.0f);

	// Para primera persona (usar dos mesh y esconder uno)
	// GetMesh()->SetOwnerNoSee(true);
	// GetMesh()->SetVisibility(false);
	// GetMesh()->SetHiddenInGame(true);

	// GetMesh()->SetupAttachment(RootComponent);

	// GetMesh()->SetRelativeLocation(FVector(0.f, 0.f, 0.f));
	GetMesh()->SetRelativeRotation(FRotator(0.f, -90.f, 0.f));
	GetCapsuleComponent()->SetCapsuleSize(34.f, 96.0f);

	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
	GetCharacterMovement()->AirControl = 1.f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetCapsuleComponent());
	CameraBoom->TargetArmLength = 300.f;
	CameraBoom->bUsePawnControlRotation = true;
	CameraBoom->bDoCollisionTest = true;
	CameraBoom->ProbeChannel = ECC_Camera;

	FPCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	FPCameraComponent->SetupAttachment(CameraBoom);
	FPCameraComponent->bUsePawnControlRotation = false;
}

void ATPCharacter::BeginPlay()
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

void ATPCharacter::Look(const FInputActionValue& Value)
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



void ATPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EIC->BindAction(IA_Move, ETriggerEvent::Triggered, this, &ATPCharacter::Move);
        EIC->BindAction(IA_Look, ETriggerEvent::Triggered, this, &ATPCharacter::Look);
	}
}


void ATPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATPCharacter::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	AddMovementInput(GetActorForwardVector(), Input.Y);
	AddMovementInput(GetActorRightVector(), Input.X);
	
	
	
}