using UnrealBuildTool;

public class CommandSystemEditor : ModuleRules
{
	public CommandSystemEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"CommandSystem",  // runtime classes the node references
			"BlueprintGraph", // UK2Node, UK2Node_ConstructObjectFromClass, UK2Node_CallFunction...
			"KismetCompiler", // FKismetCompilerContext, FKismetCompilerUtilities
			"UnrealEd"
		});
	}
}
