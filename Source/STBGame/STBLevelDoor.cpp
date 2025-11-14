// Fill out your copyright notice in the Description page of Project Settings.


#include "STBLevelDoor.h"

#include "Logging/StructuredLog.h"
#include "Net/UnrealNetwork.h"

// Sets default values
ASTBLevelDoor::ASTBLevelDoor()
{
	bIsOpen = false;
	
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	
	RootComponent = RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));

	DoorMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMeshComponent"));
	DoorMeshComponent->SetupAttachment(RootSceneComponent);
}

void ASTBLevelDoor::SetIsOpen(bool NewOpenState)
{
	bIsOpen = NewOpenState;

	/**
	 * servers need to MANUALLY call their OnRep callbacks
	 *
	 * they are technically NOT receiving a new value via replication and therefore
	 * do not receieve a "replication" event that would trigger the call
	 */
	if (GetLocalRole() == ROLE_Authority)
	{
		OnRep_IsOpen();
	}
}

void ASTBLevelDoor::OnRep_IsOpen()
{
	DoorMeshComponent->SetVisibility(!bIsOpen);
	SetActorEnableCollision(!bIsOpen);

	/** include "Logging/StructuredLog.h" */
	UE_LOGFMT(LogTemp, Log, "NEW DOOR STATE: {State}", bIsOpen);
}

void ASTBLevelDoor::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	/** be sure to include "Net/UnrealNetwork.h" */
	DOREPLIFETIME(ThisClass, bIsOpen);
}
