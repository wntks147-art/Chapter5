// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Chapter5Project : ModuleRules
{
	public Chapter5Project(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput" });
	}
}
