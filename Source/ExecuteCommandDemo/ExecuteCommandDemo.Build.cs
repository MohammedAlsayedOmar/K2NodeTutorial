using UnrealBuildTool;

public class ExecuteCommandDemo : ModuleRules
{
	public ExecuteCommandDemo(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
		PrivateDependencyModuleNames.Add("AIModule");
	}
}
