// Fill out your copyright notice in the Description page of Project Settings.

#include "StrategyGameState.h"
#include "Barracks.h"

AStrategyGameState::AStrategyGameState()
{
	Plastic = StartingPlastic;
}

void AStrategyGameState::BeginPlay()
{
	Super::BeginPlay();
	Plastic = StartingPlastic;
	OnPlasticChanged.Broadcast(Plastic);
}

bool AStrategyGameState::SpendPlastic(int32 Cost)
{
	if (Cost < 0 || Plastic < Cost)
	{
		return false;
	}
	Plastic -= Cost;
	OnPlasticChanged.Broadcast(Plastic);
	return true;
}

void AStrategyGameState::AddPlastic(int32 Amount)
{
	if (Amount <= 0)
	{
		return;
	}
	Plastic += Amount;
	OnPlasticChanged.Broadcast(Plastic);
}

void AStrategyGameState::SelectBarracks(ABarracks* NewSelection)
{
	if (SelectedBarracks == NewSelection)
	{
		return;
	}

	// Avisamos al cuartel anterior y al nuevo para que actualicen su resaltado.
	if (SelectedBarracks)
	{
		SelectedBarracks->SetSelected(false);
	}

	SelectedBarracks = NewSelection;

	if (SelectedBarracks)
	{
		SelectedBarracks->SetSelected(true);
	}

	OnBarracksSelected.Broadcast(SelectedBarracks);
}
