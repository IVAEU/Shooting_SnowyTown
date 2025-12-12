// Fill out your copyright notice in the Description page of Project Settings.


#include "SnowyTown/Public/SnowGenerator.h"

#include "SnowyTown/Public/FallingSnow.h"


// Sets default values
ASnowGenerator::ASnowGenerator()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
}

// Called when the game starts or when spawned
void ASnowGenerator::BeginPlay()
{
	Super::BeginPlay();
	PlayerPawn =  GetWorld()->GetFirstPlayerController()->GetPawn();
}

// Called every frame
void ASnowGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	CurrentTime += DeltaTime;
	if (CurrentTime >= SnowInterval)
	{
		CurrentTime = 0;
		SnowInterval -= 0.1f;
		if (SnowInterval < 0.5f) SnowInterval = 0.5f;
		SpawnSnow();
		bIsRandomSpawned = false;
	}
	else if (CurrentTime >= SnowInterval / 2.0f && !bIsRandomSpawned)
	{
		bIsRandomSpawned = true;
		SpawnSnow(SpawnWidth, SpawnDepth);
	}
}

void ASnowGenerator::SpawnSnow(float width, float depth)
{
	FVector snowLocation = GetActorLocation();
	snowLocation.X = FMath::RandRange(-(width / 2), width / 2);
	snowLocation.Y = FMath::RandRange(-(depth / 2), depth / 2);
	GetWorld()->SpawnActor<AFallingSnow>(SnowFactory, snowLocation, GetActorRotation());
}

void ASnowGenerator::SpawnSnow()
{
	if (PlayerPawn == nullptr) return;
	FVector snowLocation = PlayerPawn->GetActorLocation();
	snowLocation.Z = GetActorLocation().Z;
	GetWorld()->SpawnActor<AFallingSnow>(SnowFactory, snowLocation, GetActorRotation());
}

