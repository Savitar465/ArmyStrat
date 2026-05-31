// Fill out your copyright notice in the Description page of Project Settings.

#include "StrategyHUDWidget.h"
#include "StrategyGameState.h"
#include "Barracks.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Button.h"

void UStrategyHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Aseguramos que el cursor genere eventos de click sobre los actores.
	if (APlayerController* PC = GetOwningPlayer())
	{
		PC->bEnableClickEvents = true;
		PC->bEnableMouseOverEvents = true;
	}

	// Plástico y selección viven en el GameState, global de la partida.
	GameState = GetWorld() ? GetWorld()->GetGameState<AStrategyGameState>() : nullptr;
	if (GameState)
	{
		GameState->OnPlasticChanged.AddDynamic(this, &UStrategyHUDWidget::HandlePlasticChanged);
		GameState->OnBarracksSelected.AddDynamic(this, &UStrategyHUDWidget::HandleBarracksSelected);
	}

	// Cuartel inicial: el que ya estuviera seleccionado en el GameState.
	if (GameState)
	{
		Barracks = GameState->GetSelectedBarracks();
	}
	BindBarracksEvents();

	if (CreateUnitButton)
	{
		CreateUnitButton->OnClicked.AddDynamic(this, &UStrategyHUDWidget::HandleCreateClicked);
	}

	RefreshAll();
}

void UStrategyHUDWidget::NativeDestruct()
{
	if (GameState)
	{
		GameState->OnPlasticChanged.RemoveDynamic(this, &UStrategyHUDWidget::HandlePlasticChanged);
		GameState->OnBarracksSelected.RemoveDynamic(this, &UStrategyHUDWidget::HandleBarracksSelected);
	}
	UnbindBarracksEvents();

	if (CreateUnitButton)
	{
		CreateUnitButton->OnClicked.RemoveDynamic(this, &UStrategyHUDWidget::HandleCreateClicked);
	}

	Super::NativeDestruct();
}

void UStrategyHUDWidget::SetBarracks(ABarracks* InBarracks)
{
	if (Barracks == InBarracks)
	{
		return;
	}
	UnbindBarracksEvents();
	Barracks = InBarracks;
	BindBarracksEvents();
	RefreshAll();
}

void UStrategyHUDWidget::HandleBarracksSelected(ABarracks* NewSelection)
{
	// El GameState nos avisa qué cuartel está seleccionado: lo seguimos.
	SetBarracks(NewSelection);
}

void UStrategyHUDWidget::BindBarracksEvents()
{
	if (!Barracks)
	{
		return;
	}
	Barracks->OnBuildProgress.AddDynamic(this, &UStrategyHUDWidget::HandleBuildProgress);
	Barracks->OnQueueChanged.AddDynamic(this, &UStrategyHUDWidget::HandleQueueChanged);
}

void UStrategyHUDWidget::UnbindBarracksEvents()
{
	if (!Barracks)
	{
		return;
	}
	Barracks->OnBuildProgress.RemoveDynamic(this, &UStrategyHUDWidget::HandleBuildProgress);
	Barracks->OnQueueChanged.RemoveDynamic(this, &UStrategyHUDWidget::HandleQueueChanged);
}

void UStrategyHUDWidget::HandlePlasticChanged(int32 NewPlastic)
{
	if (PlasticText)
	{
		PlasticText->SetText(FText::Format(
			NSLOCTEXT("Strategy", "PlasticFmt", "Plástico: {0}"),
			FText::AsNumber(NewPlastic)));
	}

	UpdateInteractable();
}

void UStrategyHUDWidget::UpdateInteractable()
{
	if (!CreateUnitButton)
	{
		return;
	}

	// El botón se habilita solo si hay cuartel seleccionado y alcanza el plástico.
	const bool bHasBarracks = (Barracks != nullptr);
	const bool bCanAfford = GameState && Barracks && GameState->GetPlastic() >= Barracks->GetPlasticCost();
	CreateUnitButton->SetIsEnabled(bHasBarracks && bCanAfford);
}

void UStrategyHUDWidget::HandleBuildProgress(float Progress01)
{
	if (BuildProgressBar)
	{
		BuildProgressBar->SetPercent(Progress01);
	}
}

void UStrategyHUDWidget::HandleQueueChanged(int32 QueueSize)
{
	if (QueueText)
	{
		QueueText->SetText(FText::Format(
			NSLOCTEXT("Strategy", "QueueFmt", "En cola: {0}"),
			FText::AsNumber(QueueSize)));
	}

	// Si la cola queda vacía, la barra vuelve a 0.
	if (BuildProgressBar && QueueSize <= 0)
	{
		BuildProgressBar->SetPercent(0.0f);
	}
}

void UStrategyHUDWidget::HandleCreateClicked()
{
	if (Barracks)
	{
		Barracks->QueueUnit();
	}
}

void UStrategyHUDWidget::RefreshAll()
{
	// Pinta el estado actual sin esperar al primer evento.
	if (GameState)
	{
		HandlePlasticChanged(GameState->GetPlastic());
	}

	if (Barracks)
	{
		HandleBuildProgress(Barracks->GetCurrentProgress01());
		HandleQueueChanged(Barracks->GetQueueSize());
	}
	else
	{
		// Sin cuartel seleccionado: barra y cola a cero.
		HandleBuildProgress(0.0f);
		HandleQueueChanged(0);
	}

	UpdateInteractable();
}
