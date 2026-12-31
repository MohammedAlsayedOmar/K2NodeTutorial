using UnrealBuildTool;

public class CommandSystem : ModuleRules
{
	public CommandSystem(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "AIModule", "GameplayTasks" });

		// UE 5.9 moved Cascade (UParticleSystem, used by Hack Terminal's Effect) out of Engine into the Cascade plugin.
		if (Target.Version.MajorVersion > 5 || Target.Version.MinorVersion >= 9)
		{
			PublicDependencyModuleNames.Add("CascadeRuntime");
		}
	}
}
