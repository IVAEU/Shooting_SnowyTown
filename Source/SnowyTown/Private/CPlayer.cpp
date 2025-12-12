// Fill out your copyright notice in the Description page of Project Settings.


#include "CPlayer.h"

#include "SnowBullet.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
ACPlayer::ACPlayer()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CurrentHealth = MaxHealth;
}

// Called when the game starts or when spawned
void ACPlayer::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector location = GetActorLocation();
	InputDirection.Normalize();
	FVector newLocation = location + InputDirection * MoveSpeed * DeltaTime;
	SetActorLocation(newLocation, true);
}

// Called to bind functionality to input
void ACPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("Horizontal"), this, &ACPlayer::Horizontal);
	PlayerInputComponent->BindAxis(TEXT("Vertical"), this, &ACPlayer::Vertical);
	PlayerInputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ACPlayer::ThrowSnow);
}

void ACPlayer::Horizontal(float value)
{
	InputDirection.Y = value;
}

void ACPlayer::Vertical(float value)
{
	InputDirection.X = value;
}

void ACPlayer::TakeDamage(int DamageAmount)
{
	CurrentHealth -= DamageAmount;
	if (CurrentHealth <= 0)
	{
		Death();
	}
}

void ACPlayer::Death()
{
	UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, false);
}

void ACPlayer::AddSnow(int Amount)
{
	SnowCount += Amount;
}

void ACPlayer::ThrowSnow()
{
	if (SnowCount > 0)
	{
		SnowCount--;
		GetWorld()->SpawnActor<ASnowBullet>(BulletFactory, GetActorLocation(), GetActorRotation());
	}
}

