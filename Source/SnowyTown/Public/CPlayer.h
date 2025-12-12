// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CPlayer.generated.h"

class ASnowBullet;

UCLASS()
class SNOWYTOWN_API ACPlayer : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ACPlayer();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void Horizontal(float value);
	void Vertical(float value);
	
	void TakeDamage(int DamageAmount);
	void Death();

	void AddSnow(int Amount);
	void ThrowSnow();
	

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int MaxHealth = 5;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int CurrentHealth = 0;

	FVector InputDirection;
	UPROPERTY(EditAnywhere)
	float MoveSpeed = 200;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	int SnowCount;
	UPROPERTY(EditAnywhere)
	TSubclassOf<ASnowBullet> BulletFactory;
};
