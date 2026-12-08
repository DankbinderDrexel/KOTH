// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "KOTHTypes.h"
#include "KOTHPlayerState.generated.h"

/**
 * 
 */
UCLASS()
class KOTH_NETWORKING_API AKOTHPlayerState : public APlayerState
{
	GENERATED_BODY()
	
public:
	ETeam GetTeam() const;
	void SetTeam(ETeam NewTeam);
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
private:
	UPROPERTY(ReplicatedUsing = OnRep_Team)
	ETeam Team = ETeam::None;

	UFUNCTION()
	void OnRep_Team();
	
};
