// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "StrategyGameState.generated.h"

class ABarracks;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlasticChanged, int32, NewPlastic);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBarracksSelected, ABarracks*, SelectedBarracks);

UCLASS()
class AStrategyGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	AStrategyGameState();

	UFUNCTION(BlueprintPure, Category = "Resources")
	int32 GetPlastic() const { return Plastic; }

	UFUNCTION(BlueprintCallable, Category = "Resources")
	bool CanAfford(int32 Cost) const { return Plastic >= Cost; }

	UFUNCTION(BlueprintCallable, Category = "Resources")
	bool SpendPlastic(int32 Cost);

	UFUNCTION(BlueprintCallable, Category = "Resources")
	void AddPlastic(int32 Amount);

	UPROPERTY(BlueprintAssignable, Category = "Resources")
	FOnPlasticChanged OnPlasticChanged;

	// --- Selección de cuartel ---

	/** Marca un cuartel como seleccionado (o nullptr para deseleccionar). */
	UFUNCTION(BlueprintCallable, Category = "Selection")
	void SelectBarracks(ABarracks* NewSelection);

	UFUNCTION(BlueprintPure, Category = "Selection")
	ABarracks* GetSelectedBarracks() const { return SelectedBarracks; }

	/** Se dispara cada vez que cambia el cuartel seleccionado. */
	UPROPERTY(BlueprintAssignable, Category = "Selection")
	FOnBarracksSelected OnBarracksSelected;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Resources", meta = (ClampMin = "0"))
	int32 StartingPlastic = 2000;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Resources")
	int32 Plastic = 2000;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Selection")
	TObjectPtr<ABarracks> SelectedBarracks;

	virtual void BeginPlay() override;
};
