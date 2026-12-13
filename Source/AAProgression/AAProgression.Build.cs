using UnrealBuildTool;

public class AAProgression : ModuleRules
{
	public AAProgression(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "AAItems", "AxImGui", "Core", "CoreUObject", "Engine", "GameplayTags", "NetCore", "NetVars" });
	}
}
