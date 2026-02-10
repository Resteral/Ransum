// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Ransum : ModuleRules
{
	public Ransum(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG", "Niagara", "AIModule", "NavigationSystem", "HTTP", "Json", "GenAI", "JsonUtilities", "ChaosVehicles" });

        if (Target.bBuildEditor)
        {
            PrivateDependencyModuleNames.AddRange(new string[] { "UnrealEd", "AutomationController" });
        }
	}
}
