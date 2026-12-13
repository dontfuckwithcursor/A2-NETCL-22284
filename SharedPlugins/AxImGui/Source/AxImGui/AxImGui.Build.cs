using UnrealBuildTool;

public class AxImGui : ModuleRules
{
	public AxImGui(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "ImGui", "NetCore" }); // ImGui: carried CL 22284 A2ImGui code (the generator only sees reflection deps)
	}
}
