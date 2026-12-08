// Fill out your copyright notice in the Description page of Project Settings.


#include "KOTHHUDWidget.h"
#include "Components/ProgressBar.h"
#include "Kismet/GameplayStatics.h"
#include "KOTHCaptureZone.h"

void UKOTHHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	Zone = Cast<AKOTHCaptureZone>(UGameplayStatics::GetActorOfClass(GetWorld(), AKOTHCaptureZone::StaticClass()));
}

void UKOTHHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (!Zone.IsValid())
	{
		Zone = Cast<AKOTHCaptureZone>(UGameplayStatics::GetActorOfClass(GetWorld(), AKOTHCaptureZone::StaticClass()));
		if (!Zone.IsValid())
		{
			return;
		}
	}

	if (!CaptureProgressBar)
	{
		return;
	}

	const float TargetProgress = Zone->GetCaptureProgress();
	DisplayedProgress = FMath::FInterpTo(DisplayedProgress, TargetProgress, InDeltaTime, 8.f);
	CaptureProgressBar->SetPercent(DisplayedProgress);

	FLinearColor BarColor = NeutralColor;
	if (Zone->GetCapturingTeam() == ETeam::TeamA)
	{
		BarColor = TeamAColor;
	}
	else if (Zone->GetCapturingTeam() == ETeam::TeamB)
	{
		BarColor = TeamBColor;
	}
	CaptureProgressBar->SetFillColorAndOpacity(BarColor);
}