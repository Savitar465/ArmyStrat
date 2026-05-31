// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Barracks.generated.h"

class UStaticMeshComponent;
class UArrowComponent;
class APawn;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnQueueChanged, int32, QueueSize);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuildProgress, float, Progress01);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnUnitSpawned, APawn*, Soldier);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuildFailed, const FString&, Reason);

UCLASS()
class ABarracks : public AActor
{
	GENERATED_BODY()

public:
	ABarracks();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Barracks")
	APawn* SpawnSoldier();

	UFUNCTION(BlueprintCallable, Category = "Barracks")
	bool QueueUnit();

	UFUNCTION(BlueprintCallable, Category = "Barracks")
	void CancelLastInQueue();

	UFUNCTION(BlueprintPure, Category = "Barracks")
	int32 GetQueueSize() const { return QueuedUnits; }

	UFUNCTION(BlueprintPure, Category = "Barracks")
	float GetCurrentProgress01() const;

	UFUNCTION(BlueprintPure, Category = "Barracks")
	int32 GetPlasticCost() const { return PlasticCost; }

	UFUNCTION(BlueprintPure, Category = "Barracks")
	float GetBuildTime() const { return BuildTime; }

	/** Activa/desactiva el resaltado de selección. Lo llama el GameState. */
	UFUNCTION(BlueprintCallable, Category = "Barracks|Selection")
	void SetSelected(bool bSelected);

	UFUNCTION(BlueprintPure, Category = "Barracks|Selection")
	bool IsSelected() const { return bIsSelected; }

	UPROPERTY(BlueprintAssignable, Category = "Barracks|Events")
	FOnQueueChanged OnQueueChanged;

	UPROPERTY(BlueprintAssignable, Category = "Barracks|Events")
	FOnBuildProgress OnBuildProgress;

	UPROPERTY(BlueprintAssignable, Category = "Barracks|Events")
	FOnUnitSpawned OnUnitSpawned;

	UPROPERTY(BlueprintAssignable, Category = "Barracks|Events")
	FOnBuildFailed OnBuildFailed;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Barracks|Components")
	TObjectPtr<UStaticMeshComponent> BuildingMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Barracks|Components")
	TObjectPtr<UArrowComponent> SpawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barracks|Spawning")
	TSubclassOf<APawn> SoldierClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barracks|Spawning", meta = (ClampMin = "0"))
	int32 MaxSoldiers = 10;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barracks|Spawning", meta = (ClampMin = "0"))
	int32 MaxQueueSize = 8;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barracks|Economy", meta = (ClampMin = "0"))
	int32 PlasticCost = 20;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Barracks|Economy", meta = (ClampMin = "0.1"))
	float BuildTime = 5.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Barracks|Spawning")
	int32 SpawnedCount = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Barracks|Spawning")
	int32 QueuedUnits = 0;

private:
	float BuildElapsed = 0.0f;
	bool bBuilding = false;
	bool bIsSelected = false;

	void StartNextBuild();
	void FinishCurrentBuild();
};
