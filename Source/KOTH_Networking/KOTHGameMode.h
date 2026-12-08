// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "KOTHGameMode.generated.h"

/**
 * 
 */
UCLASS()
class KOTH_NETWORKING_API AKOTHGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	virtual void PostLogin(APlayerController*NewPlayer) override;
};
