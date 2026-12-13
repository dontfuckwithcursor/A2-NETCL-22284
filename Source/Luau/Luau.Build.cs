using UnrealBuildTool;

public class Luau : ModuleRules
{
	public Luau(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		bLegacyPublicIncludePaths = true;
		ShadowVariableWarningLevel = WarningLevel.Warning;
		bValidateCircularDependencies = false;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "DeveloperSettings", "Engine", "InputCore", "LuauLib", "NetCore" });
		PrivateDependencyModuleNames.Add("Json"); // LuaType::DescribeTypeJson (slot 10) returns an FJsonObject
		PrivateDependencyModuleNames.Add("ImGui"); // the Luau "Gui" namespace (ULuauVM::BindEngineTypes) and FLuauScriptLog::Draw
		// FLuauScriptLog::Draw uses the A2ImGui FString InputText wrapper (0x14461b240). A2ImGui depends only on engine modules and ImGuiLibrary (no cycle).
		PrivateDependencyModuleNames.Add("AxImGui"); // CL 31419: A2ImGui -> AxImGui (module renamed); TODO(ida31419): verify the callee in the 31419 binary
		// Luau raises script errors as C++ exceptions (LUA_USE_LONGJMP 0): frames between lua_* calls must unwind cleanly.
		bEnableExceptions = true;
	}
}
