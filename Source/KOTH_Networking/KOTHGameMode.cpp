// Fill out your copyright notice in the Description page of Project Settings.


#include "KOTHGameMode.h"

#include "KOTHPlayerState.h"
#include "GameFramework/GameStateBase.h"

void AKOTHGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	
	AKOTHPlayerState* NewPS = NewPlayer->GetPlayerState<AKOTHPlayerState>();
	if (!NewPS) { return; }
	
	int32 CountA = 0;
	int32 CountB = 0;
	for (APlayerState* Each : GameState->PlayerArray)
	{
		AKOTHPlayerState* MyPS = Cast<AKOTHPlayerState>(Each);
		if (!MyPS) { continue; }
		if (MyPS->GetTeam() == ETeam::TeamA) {CountA++;	}
		else if (MyPS->GetTeam() == ETeam::TeamB) {CountB++; }
	}
	
	if (CountA > CountB) { NewPS->SetTeam(ETeam::TeamB); }
	else {NewPS->SetTeam(ETeam::TeamA); }
}
