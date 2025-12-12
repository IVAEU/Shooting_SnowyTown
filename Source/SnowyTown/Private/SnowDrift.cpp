// Fill out your copyright notice in the Description page of Project Settings.


#include "SnowDrift.h"
#include "Components/SphereComponent.h"
#include "SnowyTown/Public/CPlayer.h"

// Sets default values
ASnowDrift::ASnowDrift()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComp;

	SphereComp->InitSphereRadius(50.f);

	SphereComp->SetCollisionObjectType(ECC_WorldDynamic);
	SphereComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereComp->SetCollisionResponseToAllChannels(ECR_Block);
	SphereComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	SphereComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	SphereComp->SetGenerateOverlapEvents(true);
	SphereComp->SetNotifyRigidBodyCollision(true);
	SphereComp->OnComponentHit.AddDynamic(this, &ASnowDrift::OnComponentHit);
	SphereComp->OnComponentBeginOverlap.AddDynamic(this, &ASnowDrift::OnComponentBeginOverlap);
}

// Called when the game starts or when spawned
void ASnowDrift::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ASnowDrift::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ASnowDrift::OnComponentBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	UE_LOG(LogTemp, Display, TEXT("ASnowDrift::OnComponentBeginOverlap"));
	ACPlayer* Player = Cast<ACPlayer>(OtherActor);
	if (IsValid(Player))
	{
		Player->AddSnow(1);
		Destroy();
	}
}

void ASnowDrift::OnComponentHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	FVector NormalImpulse, const FHitResult& Hit)
{
	ACPlayer* Player = Cast<ACPlayer>(OtherActor);
	if (IsValid(Player))
	{
		Player->AddSnow(1);
		Destroy();
	}
}

