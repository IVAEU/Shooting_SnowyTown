// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FallingSnow.generated.h"

class USphereComponent;
class ASnowDrift;

UCLASS()
class SNOWYTOWN_API AFallingSnow : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AFallingSnow();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UFUNCTION()
	void OnComponentHit(
		UPrimitiveComponent* HitComp,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComp,
		FVector NormalImpulse,
		const FHitResult& Hit)
	;



public:
	UPROPERTY(EditAnywhere)
	TSubclassOf<ASnowDrift> DriftFactory;
	
	UPROPERTY(EditAnywhere)
	float FallSpeed;
	FVector Direction = FVector::DownVector;
	UPROPERTY(EditAnywhere)
	USphereComponent* SphereComp;
};
