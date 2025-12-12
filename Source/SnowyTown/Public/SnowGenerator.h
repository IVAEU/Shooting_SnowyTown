// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SnowGenerator.generated.h"

class AFallingSnow;

UCLASS()
class SNOWYTOWN_API ASnowGenerator : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASnowGenerator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	void SpawnSnow(float width, float depth);
	void SpawnSnow();

public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<AFallingSnow> SnowFactory;

	UPROPERTY(EditAnywhere)
	float SnowInterval = 3;
	float CurrentTime = 0;
	UPROPERTY(EditAnywhere)
	float SpawnWidth = 1000;
	UPROPERTY(EditAnywhere)
	float SpawnDepth = 1000;

	APawn* PlayerPawn;
	bool bIsRandomSpawned = false;
};
