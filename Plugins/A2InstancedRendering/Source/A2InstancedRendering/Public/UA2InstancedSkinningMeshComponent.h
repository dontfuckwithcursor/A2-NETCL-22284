// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
// @reconstructed (header) Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2InstancedRenderingTypes.h"
#include "Components/MeshComponent.h"
#include "UA2InstancedSkinningMeshComponent.generated.h"

class UMaterialInstanceDynamic;
class USkeletalMesh;
class FA2InstancedSkinningMeshRenderData;

// One instance slot of the skinning instance buffer (56-byte record, see GetInstance 0x1451ef570[22284]).
// Callers (UA2CharacterSceneManagerComponent::TickComponent 0x1454888c0) write the transposed 3x4 world matrix (12 floats)
// to *Transform and the animation-instance slot to AnimationData.
struct A2INSTANCEDRENDERING_API FA2InstancedSkinningMeshInstance
{
	float* Transform;          // +0x00
	float* BoneMatrices;       // +0x08 this instance's slice of the pending block's bone palette (NumBones 3x4 matrices; record setup 0x1451f02e0[22284])
	uint64 AnimationData;      // +0x10 caller-set pointer to NumBones 64-byte bone matrices (FA2AnimBlock64), read by the bone worker 0x144adcd60
	float* MaterialData;       // +0x18 128-byte block: 8 x float4 (CL 31419; 22284 used 80 bytes)
	int32 Unknown20;           // +0x20 always 1 (0x1451f02e0[22284])
	int32 NumBones;            // +0x24 (0x1451f02e0[22284])
	int32 NumBones28;          // +0x28 NumBones again (0x1451f02e0[22284])
	int32 Unknown2C;           // +0x2C always 1 (0x1451f02e0[22284])
	int32 LODNumInstances;     // +0x30 instance count of this record's LOD (0x1451f02e0[22284])
	int32 Unknown34;           // +0x34 never written by 0x1451f02e0[22284]

	// 0x144ae3910 (name INFERRED): MaterialData[Index * 4 .. Index * 4 + 3] = Value. Replaces the six fixed-slot setters of CL 22284.
	void SetMaterialVector(int32 Index, const FVector4f& Value);
};
// shipping size 0x5A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2INSTANCEDRENDERING_API UA2InstancedSkinningMeshComponent : public UMeshComponent
{
	GENERATED_BODY()
public:
	UPROPERTY()
	TObjectPtr<USkeletalMesh> MeshAsset; // 0x0560
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0568
	UPROPERTY()
	TArray<FA2InstancedMeshMaterialInfo> DynamicDataMaterialInfo; // 0x0570

	UA2InstancedSkinningMeshComponent(); // ictor 0x144adbab0 (FObjectInitializer::Get())

	// 0x144ae2400: sets the mesh, default lighting channels, three 2048 x 4 material-data textures, the MID of InMaterial (when set)
	// and creates the render data.
	void SetMesh(USkeletalMesh* InMesh, UMaterialInterface* InMaterial);
	// 0x144adedd0 (name INFERRED; callers SetMesh and CreateRenderState_Concurrent): with a mesh and FApp::CanEverRender(), RenderData =
	// new FA2InstancedSkinningMeshRenderData(this, MeshAsset->GetResourceForRendering(), World->FeatureLevel).
	void CreateRenderData();
	// 0x144ade7e0
	void SetInstanceCounts(const TArray<int32>& InCountsPerLOD);
	// 0x144ae1bf0
	FA2InstancedSkinningMeshInstance* GetInstance(int32 LODIndex, int32 InstanceIndex);
	// 0x144ae0630: pushes this frame's instance data and binds the current material-data texture.
	void FlushInstanceData();

	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;                                       // 0x144adec30 (shared)
	virtual void UpdateBounds() override;                                                                                     // 0x144ad8630 (shared ICF)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x144ae42a0 (shared)
	virtual bool RequiresGameThreadEndOfFrameRecreate() const override;                                                     // 0x140faaeb0 (return false)
	virtual UMaterialInterface* GetMaterial(int32 ElementIndex) const override;                                               // 0x1451ef5d0[22284]
	virtual void GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials = false) const override; // 0x144ae2130 (shared)
	virtual int32 GetNumMaterials() const override;                                                                           // 0x144ae1ce0 (shared)
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;                                                                // 0x144adf890

protected:
	virtual void OnRegister() override;                                                // 0x142e02060 (Super only)
	virtual void OnUnregister() override;                                              // 0x14381ea40 (Super only)
	virtual void CreateRenderState_Concurrent(FRegisterComponentContext* Context) override; // 0x144adf310
	virtual void SendRenderTransform_Concurrent() override;                            // 0x144ae3900 (Super only)
	virtual void SendRenderDynamicData_Concurrent() override;                          // 0x144ae38f0 (Super only)
	virtual void DestroyRenderState_Concurrent() override;                             // 0x1451edf30[22284]

public:
	// Non-reflected members (shipping offsets asserted in the .cpp).
	int32 CurrentMaterialInfoIndex = 0;                     // +0x580
	FA2InstancedSkinningMeshRenderData* RenderData = nullptr; // +0x588
	int32 TotalInstanceCount = 0;                           // +0x590
};
