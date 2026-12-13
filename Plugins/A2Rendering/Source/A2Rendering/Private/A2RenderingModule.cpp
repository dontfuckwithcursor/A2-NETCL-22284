// @reconstructed
// NOTE: mc helper #33 verify sweep. Done: the module class and StartupModule (the only non-default slot).
// NOTE:   Registrant init 0x140eba7c0 builds FLazyName(L"A2Rendering") and calls its own registrant ctor 0x144ac5b30, whose
// NOTE:   InitializeModule 0x144ad3cf0 news an 8-byte object with vtable 0x148238900: slot 1 StartupModule = 0x144ac3e10,
// NOTE:   every other slot = the IModuleInterface defaults (dtor 0x140fd09e0, empty 0x140faad80, true 0x140b9c1f0,
// NOTE:   IsGameModule false 0x140faaeb0), so ShutdownModule is not overridden. Class name inferred (UE convention).
// NOTE:   StartupModule: IPluginManager::Get() 0x14119ea60, FindPlugin(TEXT("A2Rendering")) (vt +0x68), GetBaseDir()
// NOTE:   (vt +0x20), FPaths::Combine(BaseDir, TEXT("Shaders")) (0x141111840), then AddShaderSourceDirectoryMapping(
// NOTE:   TEXT("/Plugins/A2Rendering"), ShaderDir). In shipping that call lands on the folded empty body 0x140faad80, because
// NOTE:   AddShaderSourceDirectoryMapping returns at once when FPlatformProperties::RequiresCookedData() (ShaderCore.cpp).
// NOTE:   No null check on the FindPlugin result (shipping derefs it directly).
// NOTE:   Needs "Projects" (IPluginManager) in the A2Rendering module dependencies (extra_module_deps.json, Theo).
#include "Modules/ModuleManager.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"
#include "ShaderCore.h"

class FA2RenderingModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		const FString PluginShaderDir = FPaths::Combine(IPluginManager::Get().FindPlugin(TEXT("A2Rendering"))->GetBaseDir(), TEXT("Shaders"));
		AddShaderSourceDirectoryMapping(TEXT("/Plugins/A2Rendering"), PluginShaderDir);
	}
};

IMPLEMENT_MODULE(FA2RenderingModule, A2Rendering);
