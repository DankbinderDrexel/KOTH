// Fill out your copyright notice in the Description page of Project Settings.


#include "KOTHPlayerController.h"
#include "KOTHHUDWidget.h"

void AKOTHPlayerController::BeginPlay()
{
	Super::BeginPlay();
	
	if (IsLocalController() && HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UKOTHHUDWidget>(this, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
}