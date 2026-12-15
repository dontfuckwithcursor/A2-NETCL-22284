// A2ForkCompat: let stock UE 5.4 load cooked *unversioned* packages written by the A2 engine fork.
//
// Unversioned property data addresses properties by their index in the class's property schema
// (UStruct::PropertyLink order, editor-only properties skipped). The fork added UPROPERTYs to a few
// engine classes (found by C:/RE/scripts/diff_reflection.py: shipping reflection vs A2ReflectionDump),
// so every schema index after them is off by one in stock and loading misreads the data
// (e.g. Linker.h:135 asserts when loading /Game/A2/MaterialLibrary/Utility/MM_RenderTop).
//
// For each fork-added property we insert a "sink" FProperty at the same schema position. It is
// transient (tagged save/load and the editor UI ignore it), reads and discards the serialized bytes, and
// never writes its value. Only if the cooked data marks it zero (zero mask) does the loader zero
// ElementSize bytes at its offset. For those properties the offset points at a harmless editor-only field
// (e.g. UMaterial::EditorX). Without one, the property is left non-zeroable.
#include "Engine/BlueprintGeneratedClass.h"
#include "Modules/ModuleManager.h"
#include "UObject/UnrealType.h"
#include "UObject/Class.h"
#include "UObject/UObjectGlobals.h"
#include "Misc/CoreDelegates.h"
#include "Components/SceneComponent.h"
#include "Engine/World.h"
#include "Engine/Level.h"
#include "GameFramework/Actor.h"
#include "UObject/UObjectIterator.h"
#include "UObject/UObjectHash.h"
#include "UObject/Package.h"
#include "HAL/IConsoleManager.h"

// D-31419-FORK-CVARS: the 31419 engine fork registers r.MaxDrawDistanceDisabled (static init 0x140e70a10, bool 0x149b3f8f8, ECVF_RenderThreadSafe);
// the spectator code-LOD toggle (ASpectatorCameraManagerPawn.cpp, 0x14554d220) sets it through FindConsoleVariable without a null check. UE_A2
// has no such cvar, so it is registered here with the same name, help and flags; nothing in UE_A2 reads it.
static bool GA2ForkMaxDrawDistanceDisabled = false;
static FAutoConsoleVariableRef GA2ForkCVarMaxDrawDistanceDisabled(TEXT("r.MaxDrawDistanceDisabled"), GA2ForkMaxDrawDistanceDisabled,
	TEXT("If true, max draw distance on primitive components will be ignored, and nothing will be distance culled"), ECVF_RenderThreadSafe);

DEFINE_LOG_CATEGORY_STATIC(LogA2ForkCompat, Log, All);

class FA2ForkSinkProperty : public FProperty
{
	DECLARE_FIELD(FA2ForkSinkProperty, FProperty, CASTCLASS_None)
public:
	int32 WireBytes = 1;
	void SetSinkOffset(int32 InOffset) { SetOffset_Internal(InOffset); }

	FA2ForkSinkProperty(FFieldVariant InOwner, const FName& InName, EObjectFlags InFlags)
		: FProperty(InOwner, InName, InFlags)
	{
	}

	virtual FString GetCPPType(FString* ExtendedTypeText = nullptr, uint32 CPPExportFlags = 0) const override { return TEXT("uint8"); }
	virtual FString GetCPPTypeForwardDeclaration() const override { return FString(); }
	virtual bool Identical(const void* A, const void* B, uint32 PortFlags = 0) const override { return true; }
	virtual void SerializeItem(FStructuredArchive::FSlot Slot, void* Value, void const* Defaults = nullptr) const override
	{
		// Same wire format the fork's numeric/bool property used: raw little-endian integer of WireBytes.
		switch (WireBytes)
		{
		case 1: { uint8 V = 0; Slot << V; break; }
		case 2: { uint16 V = 0; Slot << V; break; }
		case 4: { uint32 V = 0; Slot << V; break; }
		default: { uint64 V = 0; Slot << V; break; }
		}
	}
	virtual void ExportText_Internal(FString& ValueStr, const void* PropertyValueOrContainer, EPropertyPointerType PointerType, const void* DefaultValue, UObject* Parent, int32 PortFlags, UObject* ExportRootScope = nullptr) const override {}
	virtual const TCHAR* ImportText_Internal(const TCHAR* Buffer, void* ContainerOrPropertyPtr, EPropertyPointerType PointerType, UObject* OwnerObject, int32 PortFlags, FOutputDevice* ErrorText) const override { return Buffer; }
	virtual void CopyValuesInternal(void* Dest, void const* Src, int32 Count) const override {}
	virtual void ClearValueInternal(void* Data) const override {}
	virtual void DestroyValueInternal(void* Dest) const override {}
	virtual void InitializeValueInternal(void* Dest) const override {}
	virtual uint32 GetValueTypeHashInternal(const void* Src) const override { return 0; }
	virtual int32 GetMinAlignment() const override { return 1; }
	virtual bool ContainsObjectReference(TArray<const FStructProperty*>& EncounteredStructProps, EPropertyObjectReferenceType InReferenceType = EPropertyObjectReferenceType::Strong) const override { return false; }
};
IMPLEMENT_FIELD(FA2ForkSinkProperty)

namespace
{
struct FForkProp
{
	const TCHAR* Struct;     // owning class/struct path
	const TCHAR* After;      // shipping predecessor (in TFieldIterator / ChildProperties order)
	const TCHAR* Name;       // fork-added property
	int32 WireBytes;         // bytes the fork serializes for it (bitfield bool = 1, native bool = 1, float = 4, enum byte = 1)
	bool bZeroable;          // could the fork's saver put it in the zero mask? (numerics/native bools: yes, bitfield bools: no)
	const TCHAR* ZeroSink;   // stock editor-only field that may be zeroed in its place (nullptr = none)
};

// From diff_reflection.py (shipping reflection.json vs stock A2ReflectionDump). Keep in shipping order.
const FForkProp GForkProps[] = {
	{ TEXT("/Script/Engine.Material"), TEXT("bIsSky"), TEXT("bXRSoftOcclusions"), 1, false, nullptr },
	{ TEXT("/Script/Engine.Material"), TEXT("bXRSoftOcclusions"), TEXT("XRSoftOcclusionsDepthBias"), 4, true, TEXT("EditorX") },
	{ TEXT("/Script/Engine.WorldSettings"), TEXT("bForceNoPrecomputedLighting"), TEXT("bDontUseLightingScenario"), 1, false, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("bNoAlphaChannel"), TEXT("bBicubicFiltering"), 1, false, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("bBicubicFiltering"), TEXT("bAutoFiltering"), 1, true, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("bAutoFiltering"), TEXT("SuperSamplingType"), 1, true, nullptr },
	{ TEXT("/Script/Engine.StereoLayerComponent"), TEXT("SuperSamplingType"), TEXT("SharpenType"), 1, true, nullptr },
	// CL 31419 fork additions (diff of the 31419 shipping reflection vs this editor's dump).
	{ TEXT("/Script/Engine.Actor"), TEXT("PrimaryActorTick"), TEXT("AxHiddenBits"), 4, true, TEXT("PivotOffset") },
	{ TEXT("/Script/Engine.SceneComponent"), TEXT("ComponentVelocity"), TEXT("AxHiddenBits"), 4, true, TEXT("@SpriteComponent") },
	{ TEXT("/Script/Engine.WorldSettings"), TEXT("bGenerateSingleClusterForLevel"), TEXT("bExcludedFromOutsideCullingRoom"), 1, false, nullptr },
};

#if WITH_EDITORONLY_DATA
// Editor-only, non-reflected USceneComponent::SpriteComponent (8 bytes, null while a component's cooked data loads) is the
// scratch memory for a zero-masked SceneComponent sink.
struct FA2SceneComponentAccess : public USceneComponent
{
	static int32 SpriteComponentOffset() { return (int32)STRUCT_OFFSET(FA2SceneComponentAccess, SpriteComponent); }
};
#endif

FProperty* FindOwnProperty(UStruct* S, FName Name)
{
	for (FField* F = S->ChildProperties; F; F = F->Next)
	{
		if (F->GetFName() == Name) { return CastField<FProperty>(F); }
	}
	return nullptr;
}

void InjectForkProperties(bool bFinal)
{
	int32 Added = 0;
	for (const FForkProp& P : GForkProps)
	{
		UStruct* S = FindObject<UStruct>(nullptr, P.Struct);
		if (S && FindOwnProperty(S, P.Name)) { continue; }
		FProperty* Prev = S ? FindOwnProperty(S, P.After) : nullptr;
		if (!Prev)
		{
			if (bFinal) { UE_LOG(LogA2ForkCompat, Error, TEXT("%s: struct or predecessor %s not found; %s not added"), P.Struct, P.After, P.Name); }
			continue;
		}
		if (S->UnversionedGameSchema)
		{
			UE_LOG(LogA2ForkCompat, Error, TEXT("%s: unversioned schema already cached before %s was added; data already loaded with it may be wrong"), P.Struct, P.Name);
		}

		int32 Offset = 0;
		EPropertyFlags Flags = CPF_Transient | CPF_SkipSerialization;
		int32 ElementSize = P.WireBytes;
		if (P.bZeroable)
		{
			FProperty* Sink = (P.ZeroSink && P.ZeroSink[0] != TEXT('@')) ? FindOwnProperty(S, P.ZeroSink) : nullptr;
			if (Sink && Sink->GetSize() >= P.WireBytes)
			{
				Offset = Sink->GetOffset_ForInternal();
				Flags |= CPF_ZeroConstructor | CPF_NoDestructor | CPF_IsPlainOldData;
			}
#if WITH_EDITORONLY_DATA
			else if (P.ZeroSink && FCString::Strcmp(P.ZeroSink, TEXT("@SpriteComponent")) == 0)
			{
				Offset = FA2SceneComponentAccess::SpriteComponentOffset();
				Flags |= CPF_ZeroConstructor | CPF_NoDestructor | CPF_IsPlainOldData;
			}
#endif
			else
			{
				// No scratch memory: a zero-masked value would hit a checkf in LoadZero. Classes in this state
				// are not referenced by A2 content (checked with legacypkg imports).
				UE_LOG(LogA2ForkCompat, Log, TEXT("%s.%s: no zero sink, non-zeroable"), P.Struct, P.Name);
			}
		}

		FA2ForkSinkProperty* NewProp = new FA2ForkSinkProperty(S, FName(P.Name), RF_Public | RF_MarkAsNative);
		NewProp->PropertyFlags = Flags;
		NewProp->SetSinkOffset(Offset);
		NewProp->WireBytes = P.WireBytes;
		NewProp->ArrayDim = 1;
		NewProp->ElementSize = ElementSize;
		// Splice into ChildProperties (so any later relink of S or of a subclass keeps it) and into the
		// already-linked PropertyLink chain (shared PropertyLinkNext pointers -> fixes S and all subclasses).
		NewProp->Next = Prev->Next;
		Prev->Next = NewProp;
		NewProp->PropertyLinkNext = Prev->PropertyLinkNext;
		Prev->PropertyLinkNext = NewProp;
		++Added;
	}
	if (Added || bFinal) { UE_LOG(LogA2ForkCompat, Display, TEXT("A2ForkCompat: added %d fork property sink(s)%s"), Added, bFinal ? TEXT(" (final pass)") : TEXT("")); }
}
}

namespace
{
// Cooked Blueprint classes loaded into the editor keep CLASS_ReplicationDataIsSetUp with empty ClassReps / NetFields, so the
// net driver builds an empty replication layout for them and asserts as soon as one is replicated (FRepLayout::InitFromClass,
// RemoteRole index 4 into an empty Parents array). A class that has fewer records than its parent cannot be right: clear the
// flag and let the engine rebuild them. Parents first. CODE_DEVIATIONS D-31419-COOKED-CLASSREPS.
void RepairClassReplicationData(UClass* Class)
{
	if (Class == nullptr || Class->HasAnyClassFlags(CLASS_Native))
	{
		return;
	}
	UClass* SuperClass = Class->GetSuperClass();
	RepairClassReplicationData(SuperClass);
	if (SuperClass == nullptr || !Class->HasAnyClassFlags(CLASS_ReplicationDataIsSetUp))
	{
		return;
	}
	SuperClass->SetUpRuntimeReplicationData();
	if (Class->ClassReps.Num() < SuperClass->ClassReps.Num())
	{
		Class->ClassFlags &= ~CLASS_ReplicationDataIsSetUp;
		Class->SetUpRuntimeReplicationData();
	}
}

void RepairAllClassReplicationData()
{
	for (TObjectIterator<UClass> It; It; ++It)
	{
		RepairClassReplicationData(*It);
	}
}
}

class FA2ForkCompatModule : public IModuleInterface
{
public:
	virtual void StartupModule() override
	{
		// PreDefault: Engine's classes are constructed and linked, no cooked game content has loaded yet.
		// Retry once all startup modules are in (structs from modules that load later).
		InjectForkProperties(false);
		FCoreDelegates::OnAllModuleLoadingPhasesComplete.AddStatic(&InjectForkProperties, true);
		// Classes come in with the world's packages or later; repair them before any of their actors can be replicated.
		FWorldDelegates::OnPostWorldInitialization.AddLambda([](UWorld*, const UWorld::InitializationValues) { RepairAllClassReplicationData(); });
		// Level instances and streamed levels bring their own level script classes (in /Temp packages for level instances).
		FWorldDelegates::LevelAddedToWorld.AddLambda([](ULevel* Level, UWorld*)
		{
			if (Level == nullptr)
			{
				return;
			}
			for (AActor* Actor : Level->Actors)
			{
				if (Actor != nullptr)
				{
					RepairClassReplicationData(Actor->GetClass());
				}
			}
		});
		FCoreUObjectDelegates::OnAssetLoaded.AddLambda([](UObject* Object)
		{
			if (UClass* Class = Cast<UClass>(Object))
			{
				RepairClassReplicationData(Class);
			}
		});
#if WITH_EDITOR
		// Packages loaded after a world initialised (the client's map, streamed level instances, classes loaded on demand).
		FCoreUObjectDelegates::OnEndLoadPackage.AddLambda([](const FEndLoadPackageContext& Context)
		{
			for (UPackage* Package : Context.LoadedPackages)
			{
				// Cooked prefab blueprints (D-31419-PREFAB-GC): their generated class is the asset but is not RF_Standalone, while the cooked
				// package's editor metadata is, so the editor GC can purge the class and leave a "fully loaded" package behind that
				// UObjectLibrary::LoadBlueprintsFromPath (USandboxEngine::LoadPrefabCollections) then skips. Keep these classes like the
				// editor keeps a UBlueprint.
				const bool bCookedPrefab = Package != nullptr && Package->GetName().StartsWith(TEXT("/Game/A2/Prefabs/")); // all of Content/ is cooked
				ForEachObjectWithPackage(Package, [bCookedPrefab, Package](UObject* Object)
				{
					if (UClass* Class = Cast<UClass>(Object))
					{
						RepairClassReplicationData(Class);
						if (bCookedPrefab && Class->GetOuter() == Package && Cast<UBlueprintGeneratedClass>(Class) != nullptr)
						{
							Class->SetFlags(RF_Standalone);
						}
					}
					return true;
				}, false);
			}
		});
#endif
	}
};
IMPLEMENT_MODULE(FA2ForkCompatModule, A2ForkCompat)
