// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SandboxEngineTypes.h"
#include "UObject/NoExportTypes.h"
#include "USelectableTransform.h"
#include "NetVarRef.h"
#include "UPrefabComponent.generated.h"

struct FNetworkedObjectPrefabData;
class USandboxEngine;

class AActor;
class UA2Object;
class ULE_ComponentGenerator;
class ULoadedGameMode;
class ULuauBehavior;
class ULuauScriptComponent;
class UObjectPrefabDefinition;
class UObjectPrefabDefinitionSettings;
class UStaticMeshComponent;

// shipping size 0x2D0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class SANDBOXENGINE_API UPrefabComponent : public UActorComponent, public ISelectableTransform
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_DELEGATE(FGenericVoidDelegate);
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	bool bShouldTickWhenVisible = false; // 0x00B0
	UPROPERTY(Instanced)
	TObjectPtr<UA2Object> A2Object; // 0x00B8
	UPROPERTY(EditAnywhere, Replicated, Category="A2")
	FPrefabComponentID NetworkGUId; // 0x00C0
	UPROPERTY(EditAnywhere, Instanced, Category="A2")
	TObjectPtr<UObjectPrefabDefinitionSettings> Settings; // 0x00D0
	UPROPERTY()
	TArray<TObjectPtr<UStaticMeshComponent>> StaticMeshes; // 0x00D8
	UPROPERTY(EditAnywhere, Replicated, Category="A2")
	bool isLocked = false; // 0x00E9
	UPROPERTY()
	TObjectPtr<UObjectPrefabDefinition> prefabDefinition; // 0x00F0
	UPROPERTY(Instanced)
	TObjectPtr<ULuauScriptComponent> scriptComponent; // 0x00F8
	UPROPERTY()
	TMap<FString, TObjectPtr<ULuauBehavior>> CComponentsIDTable; // 0x0168
	UPROPERTY()
	TMap<FString, TObjectPtr<ULuauBehavior>> CComponentsNameTable; // 0x01B8
	UPROPERTY()
	TObjectPtr<AActor> actor; // 0x0260
	UPROPERTY()
	TArray<TObjectPtr<AActor>> subActors; // 0x0278
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<ULoadedGameMode> Gamemode; // 0x02B8

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	int32 LODIndex = INDEX_NONE; // shipping +0x394, index into UPrefabLODSystem::LODEntries
	TArray<ULE_ComponentGenerator*> ComponentGenerators; // shipping +0x448 (non-reflected, filled by BeginComponent)
	bool bEditorScaleOverridden = false; // shipping +0x430 (set by BP_SetEditorAbsoluteScale)
	// Shipping +0x290 / +0x2A8 / +0x2C0 / +0x2D8 (non-reflected): native multicast delegates every ULuauBehavior of the prefab binds in its
	// slot 194 (0x14476d8e0, AddUObject 0x141fc1410) to slots 199 / 199 / 200 / 197. Broadcast by the prefab state machine below. Names INFERRED.
	FSimpleMulticastDelegate OnPrefabEvent;      // +0x290 -> LuauSlot199_OnPrefabEvent
	FSimpleMulticastDelegate OnBindGameData;     // +0x2A8 -> LuauSlot200_BindGameData
	FSimpleMulticastDelegate OnUnbindNetVars;    // +0x2C0 -> LuauSlot201_UnbindNetVars
	FSimpleMulticastDelegate OnBindServerData;   // +0x2D8 -> LuauSlot198_BindServerData

	// ---- spawn runtime (USandboxEngine::SpawnPrefab 0x14472a980[22284]; shipping offsets in the comments) ----
	bool bComponentsSetUp = false;   // +0x270 (SetupBehaviors 0x144763430 runs once)
	bool bIgnoreDataTransform = false; // +0x273 (when set, data changes do not move the actor)
	int32 PrefabState = 0;           // +0x28C 0 spawned, 1 components set up, 2 active (gamemode loaded), 3 playing
	bool bSpawned = false;           // +0x390
	FNetVarRef RootRef;              // +0x3A0 the prefab's node under the gamemode's "objects"
	FString PrefabName;              // +0x3F0 data "name"

	// 0x144763430: the behaviors' Luau type binding (bridge type by component name), then the components are marked set up (state 1).
	void SetupBehaviors(USandboxEngine* Engine);
	// 0x1446e3340[22284]: the data's transform (relative to the slot) and name applied to the actor.
	void ApplyData(const FNetworkedObjectPrefabData& Data);
	// 0x1446eb6d0[22284]: the prefab node changed: re-applies the data.
	void OnPrefabDataChanged();
	// state 1 -> 2 (0x1446ef420[22284] when the gamemode is loaded): the LOD entry is enabled (+0xCA) and the behaviors bind their net vars.
	void ActivatePrefab();
	// state 2 -> 3 (0x1446ef420[22284] when the gamemode plays): external references bound into the scripts, then their "BeginPlay".
	void BeginPrefabPlay();
	void StartPrefabData();
	void RunPrefabScripts();
	void StopPrefabPlay();
	void ForEachBehavior(TFunctionRef<void(class ULuauBehavior*)> Function);
	// Teardown for USandboxEngine::DespawnPrefab (0x1446efa50[22284]): subscriptions dropped, sub actors and the actor destroyed.
	void DespawnPrefab();
	// 0x14477f6f0 (callers: EndPlay 0x144758150, AModuleSlot::EndPlay 0x144758050): the prefab stops for good (state 4). Name INFERRED.
	void ShutdownPrefab();
	// Editor transform setters (names INFERRED). The absolute ones (0x14477b0b0 / 0x14477b4a0) work in the attached slot's space; the relative
	// ones are this component's ISelectableTransform I-vtable slots 17 / 19 / 18 (0x14472a4a0 / 0x14472a5b0 / 0x14472a570; I-vtable
	// 0x1481069d0 at +0x230). Each sets bEditorScaleOverridden (+0x430), writes the value into the prefab data and moves the actor.
	void SetEditorAbsolutePosition(FVector Position);
	void SetEditorAbsoluteRotation(const FQuat& Rotation);
	void SetEditorRelativePosition(const FVector& Position);
	void SetEditorRelativeRotation(const FQuat& Rotation);
	void SetEditorRelativeScale(const FVector& Scale);
	// The data write-back the setters share (0x1446B5780[22284] on RootRef): see UPrefabComponent.cpp.
	void WritePrefabTransformLeaf(const TCHAR* ChildName, FNetVarNodePtr NewLeaf);

	UPrefabComponent(const FObjectInitializer& ObjectInitializer);
	virtual void BeginDestroy() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category="A2")
	ULE_ComponentGenerator* BeginComponent(FName ComponentName); // thunk 0x14472ac10
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorAbsolutePosition(const FVector& position); // thunk 0x14472a8b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorAbsoluteRotation(const FQuat& rotator); // thunk 0x14472a940
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorAbsoluteScale(const FVector& scale); // thunk 0x14472a9d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorRelativePosition(const FVector& position); // thunk 0x14472aa60
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorRelativeRotation(const FQuat& rotator); // thunk 0x14472aaf0
	UFUNCTION(BlueprintCallable, Category="A2")
	void BP_SetEditorRelativeScale(const FVector& scale); // thunk 0x14472ab80
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetupComponents();
};
