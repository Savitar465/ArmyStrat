// Fill out your copyright notice in the Description page of Project Settings.

#include "Barracks.h"
#include "StrategyGameState.h"
#include "Components/StaticMeshComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"

ABarracks::ABarracks()
{
	PrimaryActorTick.bCanEverTick = true;

	BuildingMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BuildingMesh"));
	RootComponent = BuildingMesh;

	SpawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("SpawnPoint"));
	SpawnPoint->SetupAttachment(RootComponent);
	SpawnPoint->SetRelativeLocation(FVector(200.0f, 0.0f, 0.0f));

	// Necesario para recibir clicks del cursor sobre el mesh.
	BuildingMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BuildingMesh->SetCollisionResponseToAllChannels(ECR_Block);
}

void ABarracks::BeginPlay()
{
	Super::BeginPlay();

	if (BuildingMesh)
	{
		// La traza de selección del controller necesita que el mesh
		// bloquee el canal de Visibility. Lo reaplicamos en runtime por
		// si el Blueprint sobreescribió la colisión.
		BuildingMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		BuildingMesh->SetCollisionObjectType(ECC_WorldStatic);
		BuildingMesh->SetCollisionResponseToAllChannels(ECR_Block);
		BuildingMesh->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	}
}

void ABarracks::SetSelected(bool bSelected)
{
	bIsSelected = bSelected;

	// Resaltado por contorno (requiere Custom Depth-Stencil en el proyecto).
	// Si no está activado, simplemente no se ve, pero no rompe nada.
	if (BuildingMesh)
	{
		BuildingMesh->SetRenderCustomDepth(bSelected);
	}
}

void ABarracks::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bBuilding)
	{
		if (QueuedUnits > 0)
		{
			StartNextBuild();
		}
		return;
	}

	BuildElapsed += DeltaSeconds;
	const float Progress = GetCurrentProgress01();
	OnBuildProgress.Broadcast(Progress);

	if (BuildElapsed >= BuildTime)
	{
		FinishCurrentBuild();
	}
}

float ABarracks::GetCurrentProgress01() const
{
	if (!bBuilding || BuildTime <= 0.0f)
	{
		return 0.0f;
	}
	return FMath::Clamp(BuildElapsed / BuildTime, 0.0f, 1.0f);
}

bool ABarracks::QueueUnit()
{
	if (!SoldierClass)
	{
		OnBuildFailed.Broadcast(TEXT("No SoldierClass set"));
		return false;
	}

	if (MaxQueueSize > 0 && QueuedUnits >= MaxQueueSize)
	{
		OnBuildFailed.Broadcast(TEXT("Queue full"));
		return false;
	}

	if (MaxSoldiers > 0 && (SpawnedCount + QueuedUnits) >= MaxSoldiers)
	{
		OnBuildFailed.Broadcast(TEXT("Max soldiers reached"));
		return false;
	}

	AStrategyGameState* GS = GetWorld() ? GetWorld()->GetGameState<AStrategyGameState>() : nullptr;
	if (!GS)
	{
		OnBuildFailed.Broadcast(TEXT("No StrategyGameState"));
		return false;
	}

	if (!GS->SpendPlastic(PlasticCost))
	{
		OnBuildFailed.Broadcast(TEXT("Not enough plastic"));
		return false;
	}

	++QueuedUnits;
	OnQueueChanged.Broadcast(QueuedUnits);

	if (!bBuilding)
	{
		StartNextBuild();
	}
	return true;
}

void ABarracks::CancelLastInQueue()
{
	// Refund only items still waiting (not the one currently building).
	if (QueuedUnits <= (bBuilding ? 1 : 0))
	{
		return;
	}

	--QueuedUnits;
	OnQueueChanged.Broadcast(QueuedUnits);

	if (AStrategyGameState* GS = GetWorld() ? GetWorld()->GetGameState<AStrategyGameState>() : nullptr)
	{
		GS->AddPlastic(PlasticCost);
	}
}

void ABarracks::StartNextBuild()
{
	if (QueuedUnits <= 0)
	{
		bBuilding = false;
		return;
	}
	bBuilding = true;
	BuildElapsed = 0.0f;
	OnBuildProgress.Broadcast(0.0f);
}

void ABarracks::FinishCurrentBuild()
{
	bBuilding = false;
	BuildElapsed = 0.0f;

	if (QueuedUnits > 0)
	{
		--QueuedUnits;
		OnQueueChanged.Broadcast(QueuedUnits);
	}

	SpawnSoldier();

	if (QueuedUnits > 0)
	{
		StartNextBuild();
	}
}

APawn* ABarracks::SpawnSoldier()
{
	if (!SoldierClass)
	{
		return nullptr;
	}

	UWorld* World = GetWorld();
	if (!World)
	{
		return nullptr;
	}

	const FVector Location = SpawnPoint ? SpawnPoint->GetComponentLocation() : GetActorLocation();
	const FRotator Rotation = SpawnPoint ? SpawnPoint->GetComponentRotation() : GetActorRotation();

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	Params.Owner = this;

	APawn* Soldier = World->SpawnActor<APawn>(SoldierClass, Location, Rotation, Params);
	if (Soldier)
	{
		++SpawnedCount;
		Soldier->SpawnDefaultController();
		OnUnitSpawned.Broadcast(Soldier);
	}
	return Soldier;
}
