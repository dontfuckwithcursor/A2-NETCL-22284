using UnrealBuildTool;

public class A2DevTools : ModuleRules
{
	public A2DevTools(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PrivateDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Json", "UnrealEd", "A2", "AAItems", "AAProgression", "NetVars", "SandboxEngine", "Luau", "LuauLib" });
	}
}
