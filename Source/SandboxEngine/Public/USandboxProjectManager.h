// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "SandboxEngineTypes.h"
#include "Subsystems/WorldSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "USandboxProjectManager.generated.h"

class UObject;
class UProjectEnvironment;
class USandboxCompiler;
class USandboxProject;
class USandboxProjectFile;
class FJsonObject;
class USandboxProjectDataBundle;
class USandboxProjectManager;

// Shared state created by USandboxProjectManager::Initialize 0x1446e0ed0[22284] (MakeShared 0x1446b3fc0[22284]: controller vtable 0x14804ef50[22284], payload
// 0x238 bytes, ctor 0x1446bfea0[22284]). Only the manager back-pointer (+0x00) is written by the reconstructed code; the rest of the payload
// (two SRW locks at +0x08 / +0x170 and six 0x50-byte maps) belongs to the async project loading, which is not modelled. Name INFERRED.
struct FSandboxProjectLoadContext
{
	TWeakObjectPtr<USandboxProjectManager> Manager; // +0x00
};

// shipping size 0x230
UCLASS(Blueprintable, BlueprintType)
class SANDBOXENGINE_API USandboxProjectManager : public UWorldSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1446e0ed0[22284] (no Super call in shipping)
	virtual void Deinitialize() override;                                   // slot 89, 0x1447b8ac0 (no Super call in shipping)

	// Non-reflected members (shipping offsets). Names INFERRED (from the SandboxFileSystem log texts).
	TWeakObjectPtr<USandboxProjectManager> WeakThis; // +0x50 (Initialize: = this; copied into LoadContext)
	FProjectMapping BakedProjectMapping;              // +0x58  read from ProjectMappingLocation (sources = BakedFile)
	FProjectMapping RuntimeProjectMapping;            // +0x1E8 read from / saved to RuntimeProjectMappingLocation (sources = LiveFile)
	TSharedPtr<FSandboxProjectLoadContext> LoadContext; // +0x468

	// 0x149C09E20[22284] (static init 0x140ea30f0[22284]): <ProjectContentDir>/LevelDefinitions/ProjectMapping.json
	static const FString& GetProjectMappingLocation();
	// 0x149d258a8 (static init 0x140ea5170): <UserDir>/Another-Axiom/A2/SandboxProjects/ProjectMapping.json
	static const FString& GetRuntimeProjectMappingLocation();
	// 0x1446f68d0[22284] (Deinitialize): writes RuntimeProjectMapping to the runtime location. Name INFERRED.
	void SaveRuntimeProjectMapping();
	// 0x1447da9f0: clears the async flags of a bundle, its ProjectData and (recursively) its SubProjects. Name INFERRED.
	static void ClearBundleAsyncFlags(USandboxProjectDataBundle* Bundle);

public:
	UPROPERTY()
	TObjectPtr<USandboxCompiler> Compiler; // 0x0060
	UPROPERTY()
	TObjectPtr<UProjectEnvironment> BakedProjectEnvironment; // 0x0068
	UPROPERTY()
	TObjectPtr<UProjectEnvironment> RuntimeProjectEnvironment; // 0x0070
	UPROPERTY()
	TMap<FGuid, TObjectPtr<USandboxProject>> Cache_Projects; // 0x0078
	UPROPERTY()
	TMap<FProjectSource, TObjectPtr<USandboxProjectFile>> ProjectFiles; // 0x00C8
	// shipping +0x418 (non-reflected): project settings by source, filled by USandboxProjectData::SaveToFolder 0x1447023c0[22284]
	// (Add 0x1446AF210[22284]; pair stride 0xD0). Name INFERRED.
	TMap<FProjectSource, FProjectDataInstance> ProjectDataBySource;
	UPROPERTY()
	TMap<FString, FGuid> CloudLinksToIDs; // 0x01C8
	UPROPERTY()
	TArray<TObjectPtr<UObject>> AsyncCreatedObjects; // 0x0220

	// 0x140ea2fa0[22284] (static init of 0x149C09E10[22284]): <ProjectContentDir>/LevelDefinitions, the root of the built-in projects.
	static FString GetLevelDefinitionsDir();

	// 0x1446e8190[22284] (file form of the project load, bBuiltIn = true): Path loses a ".json" / ".a2project" / ".a2level" suffix and a leading "/",
	// then resolves under the LevelDefinitions root: a project folder (<Path>/level.json, scripts under <Path>/Scripts) or a single
	// <Path>.json level. OutLevel is the parsed level ({"value": {...}, "key": ...}); OutProjectFolder the folder scripts resolve against.
	bool LoadLevelDefinition(const FString& Path, TSharedPtr<FJsonObject>& OutLevel, FString& OutProjectFolder) const;
};
