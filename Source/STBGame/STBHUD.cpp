// Fill out your copyright notice in the Description page of Project Settings.


#include "STBHUD.h"

#include "Blueprint/UserWidget.h"

void ASTBHUD::BeginPlay()
{
	Super::BeginPlay();

	/** need to include "Blueprint/UserWidget.h" */
	WidgetInstance = CreateWidget(GetOwningPlayerController(), WidgetClass);

	if (WidgetInstance)
	{
		/** won't appear on their screen until this happens */
		WidgetInstance->AddToPlayerScreen();
	}
}
