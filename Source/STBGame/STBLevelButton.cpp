// Fill out your copyright notice in the Description page of Project Settings.


#include "STBLevelButton.h"

#include "STBLevelDoor.h"
#include "Components/SceneComponent.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "Logging/StructuredLog.h"

// Sets default values
ASTBLevelButton::ASTBLevelButton()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	RootComponent = RootSceneComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootSceneComponent"));

	ButtonMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ButtonMeshComponent"));
	ButtonMeshComponent->SetupAttachment(RootSceneComponent);

	ButtonBoxTriggerComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("ButtonBoxTriggerComponent"));
	ButtonBoxTriggerComponent->SetupAttachment(ButtonMeshComponent);
}

void ASTBLevelButton::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	/** skip call if not Server */
	if (GetLocalRole() < ROLE_Authority) { return; }

	/** be sure to include "GameFramework/Character.h" for ACharacter */
	if (ACharacter* OtherCharacter = Cast<ACharacter>(OtherActor))
	{
		/** be sure to include "Logging/StructuredLog.h" for UE_LOGFMT */
		UE_LOGFMT(LogTemp, Log, "Button Enter");

		int OldPressCount = PressCount;
		++PressCount;
		
		/** be sure to include "STBLevelDoor.h" */
		if (OldPressCount < 1)
		{
			TargetDoor->SetIsOpen(true);
		}
	}
}

void ASTBLevelButton::NotifyActorEndOverlap(AActor* OtherActor)
{
	Super::NotifyActorEndOverlap(OtherActor);

	/** skip call if not Server */
	if (GetLocalRole() < ROLE_Authority) { return; }

	/** be sure to include "GameFramework/Character.h" for UE_LOGFMT */
	if (ACharacter* OtherCharacter = Cast<ACharacter>(OtherActor))
	{
		/** be sure to include "Logging/StructuredLog.h" for UE_LOGFMT */
		UE_LOGFMT(LogTemp, Log, "Button Exit");
		
		--PressCount;
		
		/** be sure to include "STBLevelDoor.h" */
		if (PressCount < 1)
		{
			TargetDoor->SetIsOpen(false);
		}
	}
}
