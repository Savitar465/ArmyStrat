// Fill out your copyright notice in the Description page of Project Settings.

#include "StrategyPlayerController.h"
#include "StrategyGameState.h"
#include "Barracks.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "Engine/World.h"

void AStrategyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// La traza bajo el cursor necesita cursor visible.
	bShowMouseCursor = true;
}

void AStrategyPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// Enhanced Input permite varios binds a la misma acción, así que el
	// nuestro convive con el del template sin pisarlo.
	if (UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (SelectAction)
		{
			EIC->BindAction(SelectAction, ETriggerEvent::Started, this,
				&AStrategyPlayerController::HandleSelectClick);
		}
	}
}

void AStrategyPlayerController::HandleSelectClick()
{
	FHitResult Hit;
	const bool bHit = GetHitResultUnderCursorByChannel(
		UEngineTypes::ConvertToTraceType(SelectTraceChannel), false, Hit);

	ABarracks* Clicked = bHit ? Cast<ABarracks>(Hit.GetActor()) : nullptr;

	AStrategyGameState* GS = GetWorld() ? GetWorld()->GetGameState<AStrategyGameState>() : nullptr;
	if (!GS)
	{
		return;
	}

	if (Clicked)
	{
		GS->SelectBarracks(Clicked);
	}
	else if (bDeselectOnEmptyClick)
	{
		GS->SelectBarracks(nullptr);
	}
}
