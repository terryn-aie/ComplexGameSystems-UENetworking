// Fill out your copyright notice in the Description page of Project Settings.


#include "STBLevelPickup.h"

#include "STBGameCharacter.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ASTBLevelPickup::ASTBLevelPickup()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	RootComponent = RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));
	PickupMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMeshComponent"));
	PickupMeshComponent->SetupAttachment(RootSceneComponent);

	PickupMeshComponent->SetCollisionProfileName(TEXT("OverlapAll"));
}

void ASTBLevelPickup::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	/** skip call if not Server */
	if (GetLocalRole() < ROLE_Authority) { return; }
	
	if (ASTBGameCharacter* OtherCharacter = Cast<ASTBGameCharacter>(OtherActor))
	{
		/** todo award points??? */

		/** destroying this actor on the server will destroy it for everyone else */
		Destroy();
	}
}
