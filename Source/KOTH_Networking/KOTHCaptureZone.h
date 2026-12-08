// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "KOTHTypes.h"
#include "KOTHCaptureZone.generated.h"

class UBoxComponent;
class UStaticMeshComponent;
class ACharacter;
class UMaterialInstanceDynamic;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnZoneCaptured, ETeam, NewOwner);

UCLASS()
class KOTH_NETWORKING_API AKOTHCaptureZone : public AActor
{
	GENERATED_BODY()
	
	UPROPERTY(VisibleAnywhere, Category = "Zone") TObjectPtr<UBoxComponent> ZoneBox;
	UPROPERTY(VisibleAnywhere, Category = "Zone") TObjectPtr<UStaticMeshComponent> ZoneMesh;
	
public:	
	// Sets default values for this actor's properties
	AKOTHCaptureZone();
	
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	
	UFUNCTION()
	void OnZoneBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	
	UFUNCTION()
	void OnZoneEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
		
	TArray<TWeakObjectPtr<ACharacter>> Occupants;
	
	int32 TeamACount = 0;
	int32 TeamBCount = 0;
	
	void RecountOccupants();
	
	UPROPERTY(ReplicatedUsing = OnRep_OwningTeam)
	ETeam OwningTeam = ETeam::None;
	
	UPROPERTY(Replicated)
	ETeam CapturingTeam = ETeam::None;
	
	UPROPERTY(Replicated)
	float CaptureProgress = 0.f;
	
	UPROPERTY(ReplicatedUsing = OnRep_ZoneState)
	EZoneState ZoneState = EZoneState::Neutral;
	
	UFUNCTION()
	void OnRep_OwningTeam();
	
	UFUNCTION()
	void OnRep_ZoneState();
	
	UPROPERTY(EditAnywhere, Category = "Zone")
	float CaptureRate = 0.1f;
	
	UPROPERTY(EditAnywhere, Category = "Zone")
	float DecayRate = 0.05f;
	
	UPROPERTY(EditAnywhere, Category = "Zone")
	int32 MaxCapturers = 3;
	
	float UpdateInterval = 0.1f;
	
	FTimerHandle CaptureTimerHandle;
	
	void UpdateCapture();
	
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> ZoneMaterial;
	
	UPROPERTY(EditAnywhere, Category = "Zone|Colors")
	FLinearColor NeutralColor = FLinearColor(0.3f,0.3f,0.3f);
	
	UPROPERTY(EditAnywhere, Category = "Zone|Colors")
	FLinearColor CapturingColor = FLinearColor::Yellow;
	
	UPROPERTY(EditAnywhere, Category = "Zone|Colors")
	FLinearColor ContestedColor = FLinearColor(1.f, 0.4f, 0.f);
	
	UPROPERTY(EditAnywhere, Category = "Zone|Colors")
	FLinearColor TeamAColor = FLinearColor(0.3f, 0.f, 0.f);
	
	UPROPERTY(EditAnywhere, Category = "Zone|Colors")
	FLinearColor TeamBColor = FLinearColor(0.f, 0.02f, 0.3f);
	
	void RefreshVisuals();

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	ETeam GetOwningTeam() const { return OwningTeam; }
	ETeam GetCapturingTeam() const { return CapturingTeam; }
	float GetCaptureProgress() const { return CaptureProgress; }
	EZoneState GetZoneState() const { return ZoneState; }
	
	UPROPERTY(BlueprintAssignable, Category = "Zone")
	FOnZoneCaptured OnZoneCaptured;

};
