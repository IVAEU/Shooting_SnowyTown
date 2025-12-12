// Fill out your copyright notice in the Description page of Project Settings.


#include "Tree.h"

#include "Components/BoxComponent.h"
#include "SnowBullet.h"
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
ATree::ATree()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	CurrentHealth = MaxHealth;
	
	BoxComp = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));
	RootComponent = BoxComp;

	BoxComp->InitBoxExtent(FVector(100, 100, 100));

	BoxComp->SetCollisionObjectType(ECC_WorldDynamic);
	BoxComp->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	BoxComp->SetCollisionResponseToAllChannels(ECR_Block);
	BoxComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Block);
	BoxComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	BoxComp->SetGenerateOverlapEvents(false);
	BoxComp->SetNotifyRigidBodyCollision(true);
	BoxComp->OnComponentHit.AddDynamic(this, &ATree::OnComponentHit);
}

// Called when the game starts or when spawned
void ATree::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ATree::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ATree::OnComponentHit(
	UPrimitiveComponent* HitComp,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	FVector NormalImpulse,
	const FHitResult& Hit)
{
	UE_LOG(LogTemp, Display, TEXT("AFallingSnow::OnComponentHit"));
	ASnowBullet* bullet = Cast<ASnowBullet>(OtherActor);
	if (IsValid(bullet))
	{
		CurrentHealth--;
		if (CurrentHealth <= 0)
		{
			Destroy();
			UKismetSystemLibrary::QuitGame(GetWorld(), nullptr, EQuitPreference::Quit, false);
		}
		bullet->Destroy();
	}
}
 
