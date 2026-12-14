// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UObject/SoftObjectPtr.h"
#include "UA2CharacterSceneManagerComponent.generated.h"

class AActor;
class UA2AnimationSubsystem;
class UA2InstancedSkinningMeshComponent;
class UObject;
class USkeletalMesh;
class UMaterialInterface;
class APlayerRenderer;

// Non-reflected native types (bin1 #6, from TickComponent 0x1454888c0 and its helpers).

// shipping size 0x20: per-LOD statistics of a render bucket; TickComponent also keeps one array of these as frame totals.
struct FCharacterSceneLODStats
{
	int32 NumInstances;          // +0x00
	int32 Unknown04;             // +0x04 (cleared together with +0x00 as one qword by the reset 0x1453f4120[22284]; no other use seen)
	int32 NumTriangles;          // +0x08 triangles of one instance at this LOD (read only by TickComponent)
	int32 NumVertices;           // +0x0C vertices of one instance at this LOD (read only by TickComponent)
	int32 BudgetedTriangles;     // +0x10 visible triangles; the budget reduction moves these between LODs
	int32 BudgetedVertices;      // +0x14
	int32 DesiredTriangles;      // +0x18 visible triangles before the budget reduction (summed for the budget test)
	int32 DesiredVertices;       // +0x1C
};

// One instanced-skinning render bucket. RenderBuckets (+0xB8) holds pointers to these and every character entry points at the bucket
// it renders into (+0x28). CL 31419 size 0x78 (Malloc in CreateRenderBucket 0x145475280).
struct FCharacterSceneRenderBucket
{
	UA2InstancedSkinningMeshComponent* Component = nullptr; // +0x00 renderer
	USkeletalMesh* Mesh = nullptr;                      // +0x08 the mesh the bucket renders; matched by name in FindOrCreateRenderBucket 0x145479c30
	UMaterialInterface* Material = nullptr;             // +0x10 CL 31419: the renderer's CurrentSkinnedAssetMaterial; buckets are per mesh and material
	FBoxSphereBounds Bounds;                            // +0x18..+0x4F Mesh->GetBounds() (vtable +0x3E8) at bucket creation
	float BoundsRadius = 1.0f;                          // +0x50 (float)Bounds.SphereRadius; frustum sphere radius / GetMinDesiredSkeletalMeshLODLevel radius
	TArray<int32> InstanceCountPerLOD;                  // +0x58 per-frame instance write cursor per LOD
	TArray<FCharacterSceneLODStats> LODStats;           // +0x68
};

// CL 31419 size 0x60 (stride in RegisterCharacter 0x145481df0 / TickComponent 0x1454888c0): one registered character (element of the +0xA8 array).
struct FCharacterSceneEntry
{
	TSoftObjectPtr<AActor> Actor;                       // +0x00 (0x28; resolved with TSoftObjectPtr<AActor>::Get 0x143311300)
	FCharacterSceneRenderBucket* Bucket = nullptr;      // +0x28
	float MaxDrawDistanceSquared = 0.f;                 // +0x30 entries at or beyond this are not visible
	int32 NumLODs = -1;                                 // +0x34 render data LOD count, refreshed every tick
	int32 DesiredLOD = -1;                              // +0x38
	int32 VisibleLOD = -1;                              // +0x3C -1 when not visible this frame
	float Distance = 0.f;                               // +0x40 CL 31419: distance to the view origin, passed to APlayerRenderer 0x1454d4fc0
	TArray<float> LODDistanceSquaredThresholds;         // +0x48 LOD i is used from DistSq >= Thresholds[i]
	uint8 bAlwaysVisible : 1 = 0;                       // +0x58 bit0 skip the frustum test
	uint8 bVisibleThisFrame : 1 = 0;                    // +0x58 bit1
};

// shipping size 0x108
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2CharacterSceneManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<AActor> ActorForRendering; // 0x00C8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FVector ActorForRenderingLocation; // 0x00D0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	int32 TriangleRenderBudget = 0; // 0x00E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float CharacterLightingScale = 0.f; // 0x00EC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bEnableCharacterScene = false; // 0x00F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bAllowLODReductionToNonSkinned = false; // 0x00F1
	UPROPERTY()
	TObjectPtr<UA2AnimationSubsystem> AnimSys; // 0x00F8

	UFUNCTION(BlueprintCallable, Category="A2")
	static void EnableCharacterLODsNoManager(const UObject* Context, bool bNewEnable); // thunk 0x14530fdc0

	UA2CharacterSceneManagerComponent();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	// Non-reflected members (shipping offsets)
	TArray<FCharacterSceneEntry> CharacterEntries; // shipping +0xA8
	TArray<FCharacterSceneRenderBucket*> RenderBuckets; // shipping +0xB8, Reserve(3) in the ctor, emptied in EndPlay
	bool bUnknown100 = false; // shipping +0x100

	// (mc helper #46) Native registration API (non-reflected; names INFERRED, siblings of UA2GameObjectSceneManagerComponent's *NoManager).
	// 0x1453f3260[22284] (caller APlayerRenderer chassis apply 0x1454142b0[22284]): World -> AAxGameState -> CharacterSceneManagerComponent->RegisterCharacter.
	static void RegisterCharacterNoManager(AActor* Actor, const TArray<float>& LODDistances);
	// 0x145404200[22284] (callers APlayerRenderer::EndPlay 0x1454bae20 and 0x1454142b0[22284]): removes Actor's entry (RemoveAtSwap).
	static void UnregisterCharacterNoManager(AActor* Actor);
	// 0x145481df0: adds an entry for an APlayerRenderer with a USkeletalMesh and material (bucket by mesh name and material).
	void RegisterCharacter(AActor* Actor, const TArray<float>& LODDistances);

private:
	// 0x1453e1450[22284] (only caller: TickComponent; name inferred): pushes each bucket's per-LOD instance counts to its renderer.
	void UpdateBucketInstanceCounts();
	// 0x145479c30 (only caller RegisterCharacter; name INFERRED): the bucket of Renderer's mesh and material, created when missing.
	FCharacterSceneRenderBucket* FindOrCreateRenderBucket(APlayerRenderer* Renderer);
	// 0x145475280 (only caller FindOrCreateRenderBucket; name INFERRED): creates the UA2InstancedSkinningMeshComponent bucket for Renderer's mesh.
	FCharacterSceneRenderBucket* CreateRenderBucket(APlayerRenderer* Renderer);
	// 0x14547c010 (name inferred; twin of UA2GameObjectSceneManagerComponent::EnsureActorForRendering 0x14547c280): finds the
	// 'CharacterLightingLocation' tagged actor or spawns one at ActorForRenderingLocation with an "A2 Character Scene Component - Root".
	void EnsureActorForRendering();
};
