using UnrealBuildTool;

public class A2Async : ModuleRules
{
	public A2Async(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "AxImGui", "Core", "CoreUObject", "Engine", "NetCore" });
	}
}
