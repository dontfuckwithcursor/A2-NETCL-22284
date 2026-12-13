using UnrealBuildTool;

public class AxOnline : ModuleRules
{
	public AxOnline(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "AxImGui", "Core", "CoreUObject", "Engine", "NetCore" });
	}
}
