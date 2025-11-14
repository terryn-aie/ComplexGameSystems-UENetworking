// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "STBLevelPickup.generated.h"

UCLASS()
class STBGAME_API ASTBLevelPickup : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<class USceneComponent> RootSceneComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<class UStaticMeshComponent> PickupMeshComponent;
	
public:	
	// Sets default values for this actor's properties
	ASTBLevelPickup();

	/** AActor members */
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
};
