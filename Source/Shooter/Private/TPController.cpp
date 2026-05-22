#include "TPController.h"

#include "EnhancedInputSubsystems.h"
#include "TPEnhancedComponent.h"
#include "GameFramework/PlayerStart.h"
#include "Kismet/GameplayStatics.h"

void ATPController::BeginPlay()
{
	Super::BeginPlay();
	// UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), CachedSpawnPoint);
}

void ATPController::OnPawnDestroyed(AActor* DestroyedActor)
{
}

void ATPController::OnPawnDamaged(float LifePercent)
{
}


void ATPController::SetupInputComponent()
{
	Super::SetupInputComponent();
	// UEnhancedInputLocalPlayerSubsystem
	
	if (UEnhancedInputLocalPlayerSubsystem* subsys = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		for (UInputMappingContext* ctx : DefaultContext)
		{
			subsys->AddMappingContext(ctx, 0);
		}
	}
	
}

void ATPController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	InPawn->OnDestroyed.AddDynamic(this, &ATPController::OnPawnDestroyed);
	
}
