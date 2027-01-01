// Copyright Epic Games, Inc. All Rights Reserved.

using System.IO;
using UnrealBuildTool;

public class RPG : ModuleRules
{
	public RPG(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(
            new string[]
        {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",

            //GAS 모듈
            "GameplayTags",
            "GameplayAbilities",
            "GameplayTasks"


            //"MoviePlayer",
            //"AIModule"
        });

		PrivateDependencyModuleNames.AddRange(
            new string[]
            {
                "Slate",
                "SlateCore",
            }
        );

        // Uncomment if you are using Slate UI
        // PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

        // Uncomment if you are using online features
        // PrivateDependencyModuleNames.Add("OnlineSubsystem");

        // To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true

        PublicIncludePaths.Add(ModuleDirectory);
        //PublicIncludePaths.Add("RPG/Unit"); //Deprecated
        PublicIncludePaths.Add(Path.Combine(ModuleDirectory, "Unit"));


        PublicIncludePaths.AddRange(
            new string[]
            {
                ModuleDirectory,
                Path.Combine(ModuleDirectory, "Unit"),
            }
        );
    }
}
