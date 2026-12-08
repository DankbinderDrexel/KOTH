// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "KOTHPlayerController.generated.h"

class UKOTHHUDWidget;

UCLASS()
class KOTH_NETWORKING_API AKOTHPlayerController : public APlayerController
{
	GENERATED_BODY()
protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(EditAnywhere, Category = "HUD")
	TSubclassOf<UKOTHHUDWidget> HUDWidgetClass;
	
	UPROPERTY()
	TObjectPtr<UKOTHHUDWidget> HUDWidget;
};
