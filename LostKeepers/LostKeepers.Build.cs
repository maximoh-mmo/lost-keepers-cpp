// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class LostKeepers : ModuleRules
{
	public LostKeepers(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG", "GameplayTags"});

		PrivateDependencyModuleNames.AddRange(new string[] { });
	}
}
