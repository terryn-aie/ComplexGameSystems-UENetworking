// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "STBPlayScreen.generated.h"

/**
 * 
 */
UCLASS()
class STBGAME_API USTBPlayScreen : public UUserWidget
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite, meta = (BindWidget, AllowPrivateAccess))
	TObjectPtr<class UTextBlock> HealthDisplay;
};
