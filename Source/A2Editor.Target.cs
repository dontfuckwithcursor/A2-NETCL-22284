using UnrealBuildTool;

public class A2EditorTarget : TargetRules
{
	public A2EditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V5;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_4;
		ExtraModuleNames.AddRange(new string[] { "A2", "A2Async", "SandboxEngine", "AAProgression", "AAItems", "NetVars", "NetConfig", "Luau", "AAFileWatcher", "AALevelEditor_Minimal" });
	}
}
