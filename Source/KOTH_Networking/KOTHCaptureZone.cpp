// Fill out your copyright notice in the Description page of Project Settings.


#include "KOTHCaptureZone.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Character.h"
#include "KOTHPlayerState.h"
#include "Net/UnrealNetwork.h"
#include "Engine/Engine.h"
#include "Materials/MaterialInstanceDynamic.h"

// Sets default values
AKOTHCaptureZone::AKOTHCaptureZone()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	bReplicates = true;
	bAlwaysRelevant = true;
	
	ZoneBox = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	SetRootComponent(ZoneBox);
	ZoneBox->InitBoxExtent(FVector(200,200,150));
	
	ZoneMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	ZoneMesh->SetupAttachment(ZoneBox);
	
	
	ZoneBox->SetCollisionProfileName(TEXT("Trigger"));
	ZoneBox->SetGenerateOverlapEvents(true);
	ZoneBox->SetHiddenInGame(true);
	
	ZoneMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

// Called when the game starts or when spawned
void AKOTHCaptureZone::BeginPlay()
{
	Super::BeginPlay();
	
	ZoneMaterial = ZoneMesh->CreateDynamicMaterialInstance(0);
	RefreshVisuals();
	
	if (HasAuthority())
	{
		ZoneBox->OnComponentBeginOverlap.AddDynamic(this, &AKOTHCaptureZone::OnZoneBeginOverlap);
		ZoneBox->OnComponentEndOverlap.AddDynamic(this, &AKOTHCaptureZone::OnZoneEndOverlap);
		
		GetWorldTimerManager().SetTimer(CaptureTimerHandle, this, &AKOTHCaptureZone::UpdateCapture, UpdateInterval, true);
	}
}

// Called every frame
void AKOTHCaptureZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AKOTHCaptureZone::OnZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!HasAuthority())
	{
		return;
	}
	
	ACharacter* OverlappingCharacter = Cast<ACharacter>(OtherActor);
	if (!OverlappingCharacter)
	{
		return;
	}
	
	AKOTHPlayerState* OverlappingPS = OverlappingCharacter->GetPlayerState<AKOTHPlayerState>();
	if (!OverlappingPS || OverlappingPS->GetTeam() == ETeam::None)
	{
		return;
	}
		
	UE_LOG(LogTemp, Log, TEXT("Server: %s (team %d) entered zone."), *OverlappingCharacter->GetName(), static_cast<int32>(OverlappingPS->GetTeam()));
	
	Occupants.AddUnique(OverlappingCharacter);
	RecountOccupants();
}

void AKOTHCaptureZone::OnZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, 
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!HasAuthority())
	{
		return;
	}
	
	ACharacter* OverlappingCharacter = Cast<ACharacter>(OtherActor);
	if (!OverlappingCharacter)
	{
		return;
	}
	
	UE_LOG(LogTemp, Log, TEXT("Server: %s left zone."), *OverlappingCharacter->GetName());
	
	Occupants.Remove(OverlappingCharacter);
	RecountOccupants();
}

void AKOTHCaptureZone::RecountOccupants()
{
	Occupants.RemoveAll([](const TWeakObjectPtr<ACharacter>& Occupant)
	{
		return !Occupant.IsValid();
	});
	
	TeamACount = 0;
	TeamBCount = 0;
	
	for (const TWeakObjectPtr<ACharacter>& Occupant : Occupants)
	{
		if (!Occupant.IsValid())
		{
			continue;
		}
		
		AKOTHPlayerState* OccupantPS = Occupant->GetPlayerState<AKOTHPlayerState>();
		if (!OccupantPS)
		{
			continue;
		}
		
		if (OccupantPS->GetTeam() == ETeam::TeamA)
		{
			TeamACount++;
		}
		
		else if (OccupantPS->GetTeam() == ETeam::TeamB)
		{
			TeamBCount++;
		}
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Server %s TeamA=%d TeamB=%d Occupants=%d"),
		*GetName(), TeamACount, TeamBCount, Occupants.Num());
}

void AKOTHCaptureZone::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(AKOTHCaptureZone, OwningTeam);
	DOREPLIFETIME(AKOTHCaptureZone, CapturingTeam);
	DOREPLIFETIME(AKOTHCaptureZone, CaptureProgress);
	DOREPLIFETIME(AKOTHCaptureZone, ZoneState);
}

void AKOTHCaptureZone::OnRep_OwningTeam()
{
	RefreshVisuals();
}

void AKOTHCaptureZone::OnRep_ZoneState()
{
	UE_LOG(LogTemp, Warning, TEXT("Client: zone state is noe %d"), static_cast<int32>(ZoneState));
}

void AKOTHCaptureZone::UpdateCapture()
{
	RecountOccupants();
	
	RefreshVisuals();
	
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(100, 1.f, FColor::Yellow,
			FString::Printf(TEXT("Server zone: State-%d Owner=%d Capturing=%d Progress=%.2f A=%d B=%d"),
				static_cast<int32>(ZoneState), static_cast<int32>(OwningTeam), static_cast<int32>(CapturingTeam),
				CaptureProgress, TeamACount, TeamBCount));
	}
	
	const bool bTeamAPresent = TeamACount > 0;
	const bool bTeamBPresent = TeamBCount > 0;
	
	//Rule 1 Contested
	if (bTeamAPresent && bTeamBPresent)
	{
		ZoneState = EZoneState::Contested;
		return;
	}
	
	//Rule 2 No Players Inside
	if (!bTeamAPresent && !bTeamBPresent)
	{
		if (OwningTeam != ETeam::None)
		{
			ZoneState = EZoneState::Owned;
		}
		else
		{
			CaptureProgress = FMath::Max(CaptureProgress - DecayRate * UpdateInterval, 0.f);
			if (CaptureProgress <= 0.f)
			{
				CapturingTeam = ETeam::None;
			}
			ZoneState = EZoneState::Neutral;
		}
		return;
	}
	
	//One Team Inside
	const ETeam PresentTeam = bTeamAPresent ? ETeam::TeamA : ETeam::TeamB;
	
	const int32 PresentCount = bTeamAPresent ? TeamACount : TeamBCount;
	const float SpeedMultiplier = static_cast<float>(FMath::Min(PresentCount, MaxCapturers));
	const float CaptureStep = CaptureRate * SpeedMultiplier * UpdateInterval;
	
	//Rule 3 Only Owner Inside
	if (OwningTeam == PresentTeam)
	{
		CapturingTeam = PresentTeam;
		CaptureProgress = FMath::Min(CaptureProgress + CaptureStep, 1.f);
		ZoneState = EZoneState::Owned;
		return;
	}
	
	//Rule 4 Zone Takeover
	if (CapturingTeam != ETeam::None && CapturingTeam != PresentTeam)
	{
		CaptureProgress = FMath::Max(CaptureProgress - CaptureStep, 0.f);
		if (CaptureProgress <= 0.f)
		{
			OwningTeam = ETeam::None;
			CapturingTeam = PresentTeam;
		}
		ZoneState = EZoneState::Capturing;
		return;
	}
	
	//Rule 5 Owned Progress
	CapturingTeam = PresentTeam;
	CaptureProgress = FMath::Min(CaptureProgress + CaptureStep, 1.f);
	
	if (CaptureProgress >= 1.f)
	{
		OwningTeam = PresentTeam;
		ZoneState = EZoneState::Owned;
		
		OnZoneCaptured.Broadcast(PresentTeam);
		UE_LOG(LogTemp, Warning, TEXT("Server: zone captured by team %d (broadcast sent)"), static_cast<int32>(PresentTeam));
	}
	else
	{
		ZoneState = EZoneState::Capturing;
	}
}

void AKOTHCaptureZone::RefreshVisuals()
{
	if (!ZoneMaterial)
	{
		return;
	}
	
	FLinearColor NewColor = NeutralColor;
	
	switch (ZoneState)
	{
		
		case EZoneState::Capturing:
			NewColor = CapturingColor;
			break;
		case EZoneState::Contested:
			NewColor = ContestedColor;
			break;
	case EZoneState::Owned:
			NewColor = (OwningTeam == ETeam::TeamA) ? TeamAColor : TeamBColor;
		default:
			break;
	}
	
	ZoneMaterial->SetVectorParameterValue(TEXT("Tint"), NewColor);
}