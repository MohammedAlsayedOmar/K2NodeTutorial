using UnrealBuildTool;

public class ExecuteCommandDemoEditorTarget : TargetRules
{
	public ExecuteCommandDemoEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V7;

		ExtraModuleNames.Add("ExecuteCommandDemo");
	}
}
