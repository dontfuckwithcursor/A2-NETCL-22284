using UnrealBuildTool;

public class NetConfig : ModuleRules
{
	public NetConfig(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "AxImGui", "Core", "CoreUObject", "Engine", "NetCore" });
	}
}
