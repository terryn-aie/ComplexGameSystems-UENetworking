// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "STBHUD.generated.h"

/**
 * 
 */
UCLASS()
class STBGAME_API ASTBHUD : public AHUD
{
	GENERATED_BODY()
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UUserWidget> WidgetClass;
	
	UPROPERTY()
	TObjectPtr<UUserWidget> WidgetInstance;

public:
	/**
	 * Returns the UMG widget instance spawned by this class.
	 * 
	 * @return The current instance.
	 */
	UFUNCTION(BlueprintCallable)
	UUserWidget* GetWidgetInstance() { return WidgetInstance; }

protected:
	virtual void BeginPlay() override;
};
