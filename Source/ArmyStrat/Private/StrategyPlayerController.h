// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "StrategyPlayerController.generated.h"

class UInputAction;

/**
 * Controller que añade selección de cuarteles al template Strategy.
 * Se engancha a la misma acción de Enhanced Input que usa el template
 * (asignar IA_Strategy_SelectClick en los defaults del Blueprint) y, al
 * dispararse, traza bajo el cursor para encontrar un ABarracks.
 */
UCLASS()
class AStrategyPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Acción de selección. Asignar IA_Strategy_SelectClick en el BP. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Strategy|Selection")
	TObjectPtr<UInputAction> SelectAction;

	/** Canal de traza para detectar el cuartel bajo el cursor. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Strategy|Selection")
	TEnumAsByte<ECollisionChannel> SelectTraceChannel = ECC_Visibility;

	/** Si es true, hacer click en vacío deselecciona el cuartel. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Strategy|Selection")
	bool bDeselectOnEmptyClick = false;

	UFUNCTION()
	void HandleSelectClick();
};
