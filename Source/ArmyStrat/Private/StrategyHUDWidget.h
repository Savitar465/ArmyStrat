// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "StrategyHUDWidget.generated.h"

class UTextBlock;
class UProgressBar;
class UButton;
class AStrategyGameState;
class ABarracks;

/**
 * HUD que muestra el plástico disponible, el progreso de construcción
 * del cuartel y un botón para encolar/crear nuevas unidades.
 *
 * La lógica vive en C++. El diseño visual (posición de los textos,
 * la barra y el botón) se define en un Blueprint Widget (WBP) que
 * herede de esta clase. Ver explicación al final del .cpp.
 */
UCLASS()
class UStrategyHUDWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Asigna el cuartel cuyo progreso y cola se mostrarán. */
	UFUNCTION(BlueprintCallable, Category = "Strategy|HUD")
	void SetBarracks(ABarracks* InBarracks);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	// --- Widgets enlazados desde el Blueprint (deben llamarse igual) ---

	/** Texto con la cantidad de plástico. Obligatorio en el WBP. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PlasticText;

	/** Barra 0..1 con el progreso de la unidad en construcción. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> BuildProgressBar;

	/** Texto con el tamaño de la cola (opcional en el WBP). */
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> QueueText;

	/** Botón para crear/encolar una unidad. Obligatorio en el WBP. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CreateUnitButton;

private:
	UPROPERTY()
	TObjectPtr<AStrategyGameState> GameState;

	UPROPERTY()
	TObjectPtr<ABarracks> Barracks;

	// Manejadores enlazados a los delegados de las clases de juego.
	UFUNCTION()
	void HandlePlasticChanged(int32 NewPlastic);

	UFUNCTION()
	void HandleBuildProgress(float Progress01);

	UFUNCTION()
	void HandleQueueChanged(int32 QueueSize);

	UFUNCTION()
	void HandleCreateClicked();

	/** Reacciona a la selección de un cuartel hecha en el GameState. */
	UFUNCTION()
	void HandleBarracksSelected(ABarracks* NewSelection);

	void BindBarracksEvents();
	void UnbindBarracksEvents();
	void RefreshAll();
	void UpdateInteractable();
};
