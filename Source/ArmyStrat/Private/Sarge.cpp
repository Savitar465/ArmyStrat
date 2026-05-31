// Fill out your copyright notice in the Description page of Project Settings.


#include "Sarge.h"

// Sets default values
ASarge::ASarge()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void ASarge::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASarge::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ASarge::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

