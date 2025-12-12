// Fill out your copyright notice in the Description page of Project Settings.


#include "SnowyTown/Public/FallingSnow.h"

#include "SnowDrift.h"
#include "Components/SphereComponent.h"
#include "SnowyTown/Public/CPlayer.h"


// Sets default values
AFallingSnow::AFallingSnow()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComp;

	SphereComp->InitSphereRadius(50.f);

	SphereComp->SetCollisionObjectType(ECC_WorldDynamic);
	SphereComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	SphereComp->SetCollisionResponseToAllChannels(ECR_Block);
	SphereComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	SphereComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	SphereComp->SetGenerateOverlapEvents(false);
	SphereComp->SetNotifyRigidBodyCollision(true);
	SphereComp->OnComponentHit.AddDynamic(this, &AFallingSnow::OnComponentHit);
}

// Called when the game starts or when spawned
void AFallingSnow::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFallingSnow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FVector location = GetActorLocation();
	FVector newLocation = location + Direction * FallSpeed * DeltaTime;
	SetActorLocation(newLocation, true);
}

void AFallingSnow::OnComponentHit(
	UPrimitiveComponent* HitComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	UE_LOG(LogTemp, Display, TEXT("AFallingSnow::OnComponentHit"));
	ACPlayer* player = Cast<ACPlayer>(OtherActor);
	if (IsValid(player))
	{
		player->TakeDamage(1);
	}
	else
	{
		GetWorld()->SpawnActor<ASnowDrift>(DriftFactory, GetActorLocation(), GetActorRotation());
	}
	Destroy();
}