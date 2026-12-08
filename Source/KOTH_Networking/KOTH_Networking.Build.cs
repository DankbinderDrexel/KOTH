// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class KOTH_Networking : ModuleRules
{
	public KOTH_Networking(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG", "Slate", "SlateCore" });
	}
}
