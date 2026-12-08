#pragma once

#include "CoreMinimal.h"
#include "KothTypes.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class ETeam : uint8 { None, TeamA, TeamB };

UENUM(BlueprintType)
enum class EZoneState : uint8
{
	Neutral,
	Capturing,
	Contested,
	Owned
};