// Fill out your copyright notice in the Description page of Project Settings.


#include "KOTHPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "KOTH_NetworkingCharacter.h"

void AKOTHPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AKOTHPlayerState, Team);
	
	
}

ETeam AKOTHPlayerState::GetTeam() const {return Team;}

void AKOTHPlayerState::SetTeam(ETeam NewTeam)
{
	if (!HasAuthority()) {return;}
	Team = NewTeam;
	OnRep_Team();
}

void AKOTHPlayerState::OnRep_Team()
{
	if (AKOTH_NetworkingCharacter* KOTHCharacter = GetPawn<AKOTH_NetworkingCharacter>())
	{
		KOTHCharacter->ApplyTeamColor();
	}
}
