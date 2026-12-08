// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "KOTHHUDWidget.generated.h"

class UProgressBar;
class AKOTHCaptureZone;

UCLASS()
class KOTH_NETWORKING_API UKOTHHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> CaptureProgressBar;

	UPROPERTY(EditAnywhere, Category = "HUD")
	FLinearColor TeamAColor = FLinearColor(0.3f, 0.f, 0.f);

	UPROPERTY(EditAnywhere, Category = "HUD")
	FLinearColor TeamBColor = FLinearColor(0.f, 0.02f, 0.3f);

	UPROPERTY(EditAnywhere, Category = "HUD")
	FLinearColor NeutralColor = FLinearColor(0.3f, 0.3f, 0.3f);

	TWeakObjectPtr<AKOTHCaptureZone> Zone;

	float DisplayedProgress = 0.f;
};