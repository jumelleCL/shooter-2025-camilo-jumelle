#include "FPCharacter.h"

#include "FPEnhancedComponent.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AFPCharacter::AFPCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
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
	if(FPInputComponent && MyMappingContext)
	{
		FPInputComponent->SetupInput(MyMappingContext);
	}
}

void AFPCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void AFPCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

