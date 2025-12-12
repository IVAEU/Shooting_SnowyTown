// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "SnowBullet.generated.h"

UCLASS()
class SNOWYTOWN_API ASnowBullet : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ASnowBullet();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

public:
	UPROPERTY(EditAnywhere)
	float Speed;
};
