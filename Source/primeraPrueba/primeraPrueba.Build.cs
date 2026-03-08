// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class primeraPrueba : ModuleRules
{
	public primeraPrueba(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
	}
}
