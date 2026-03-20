// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class AttackProject : ModuleRules
{
	public AttackProject(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "MotionWarping", "GameplayAbilities", "Niagara" });
        PrivateDependencyModuleNames.AddRange(new string[] { "GameplayTags","GameplayTasks" ,"AIModule" });
    }
}
