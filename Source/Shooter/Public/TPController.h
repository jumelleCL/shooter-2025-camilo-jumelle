// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputSubsystemInterface.h"
#include "GameFramework/PlayerController.h"
#include "TPController.generated.h"

/**
 * 
 */
UCLASS()
class SHOOTER_API ATPController : public APlayerController
{
	GENERATED_BODY()

protected:
	UFUNCTION()
	void OnPawnDestroyed(AActor* DestroyedActor);
	
	UFUNCTION()
	void OnPawnDamaged(float LifePercent);
	
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* InPawn) override;
	
	
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultContext;
	
	UPROPERTY(EditAnywhere, Category="Shooter|Player")
	FName PlayerPawnTag = FName("Player");
	
	// Para spawnear a varios en multi?
	// TArray<AActor*> CachedSpawnPoint;
	
};
