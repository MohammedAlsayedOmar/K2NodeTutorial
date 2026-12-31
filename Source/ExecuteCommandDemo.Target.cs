using UnrealBuildTool;

public class ExecuteCommandDemoTarget : TargetRules
{
	public ExecuteCommandDemoTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.Add("ExecuteCommandDemo");
	}
}
