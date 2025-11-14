// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "STBLevelDoor.generated.h"

UCLASS()
class STBGAME_API ASTBLevelDoor : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<class USceneComponent> RootSceneComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta=(AllowPrivateAccess))
	TObjectPtr<class UStaticMeshComponent> DoorMeshComponent;
	
	/**
	 * Indicates whether the door wants to be open or not.
	 */
	UPROPERTY(EditAnywhere, BlueprintGetter=GetIsOpen, BlueprintSetter=SetIsOpen, ReplicatedUsing=OnRep_IsOpen)
	bool bIsOpen;
	
public:
	// Sets default values for this actor's properties
	ASTBLevelDoor();

	UFUNCTION(BlueprintCallable)
	bool GetIsOpen() const { return bIsOpen; }

	UFUNCTION(BlueprintCallable)
	void SetIsOpen(bool NewOpenState);
	
private:
	UFUNCTION()
	void OnRep_IsOpen();

protected:
	/** AActor members */
	
public:	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

};
