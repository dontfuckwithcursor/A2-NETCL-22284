// @wip (CL 31419 delta; was @reconstructed in CL 22284)
#pragma once

#include "CoreMinimal.h"
#include "A2InstancedRenderingTypes.h"
#include "Components/MeshComponent.h"
#include "UA2InstancedStaticMeshComponent.generated.h"

class UMaterialInstanceDynamic;
class UStaticMesh;
class UStaticMeshComponent;
class FA2InstancedStaticMeshRenderData;

// One instance slot of the static instance buffer (32-byte record, see GetInstance 0x1451ef5a0[22284]).
// Callers write the transposed 3x4 world matrix (12 floats) to *Transform.
struct A2INSTANCEDRENDERING_API FA2InstancedStaticMeshInstance
{
	float* Transform;          // +0x00
	FVector4f* CustomData;     // +0x08
	int32 Unknown10;           // +0x10 always 1 (written by the record setup 0x1451f04d0[22284]; no reader in A2InstancedRendering)
	int32 Unknown14;           // +0x14 always 1 (0x1451f04d0[22284])
	int32 LODNumInstances;     // +0x18 instance count of this record's LOD (0x1451f04d0[22284])
	int32 Unknown1C;           // +0x1C never written by 0x1451f04d0[22284]

	// 0x144ae3940 (CL 31419: eight float4 per instance; the 22284 SetCustomData4 is gone)
	void SetCustomData(int32 Index, const FVector4f& Value);
};

// shipping size 0x5A0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2INSTANCEDRENDERING_API UA2InstancedStaticMeshComponent : public UMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY()
	TObjectPtr<UStaticMesh> MeshAsset; // 0x0560
	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> MID; // 0x0568
	UPROPERTY()
	TArray<FA2InstancedMeshMaterialInfo> DynamicDataMaterialInfo; // 0x0570

	UA2InstancedStaticMeshComponent(); // ictor 0x144adbb60 (FObjectInitializer::Get())

	// 0x1451f00d0[22284]: takes the mesh and lighting channels of InComponent; with bInUseDynamicData, three material-data textures.
	void InitFromStaticMeshComponent(UStaticMeshComponent* InComponent, bool bInUseDynamicData);
	// 0x144adeee0 (name INFERRED; callers InitFromStaticMeshComponent and CreateRenderState_Concurrent): with a mesh and
	// FApp::CanEverRender(), RenderData = new FA2InstancedStaticMeshRenderData(this, MeshAsset->GetRenderData(), World->FeatureLevel).
	void CreateRenderData();
	// 0x1451ec1d0[22284]
	void SetInstanceCounts(const TArray<int32>& InCountsPerLOD);
	// 0x1451ef5a0[22284]
	FA2InstancedStaticMeshInstance* GetInstance(int32 LODIndex, int32 InstanceIndex);
	// 0x1451ee1a0[22284]: pushes this frame's instance data and binds the current material-data texture.
	void FlushInstanceData();

	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;                                       // 0x144adec30 (shared)
	virtual void UpdateBounds() override;                                                                                     // 0x144ad8630 (shared ICF)
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x144ae42a0 (shared)
	virtual bool RequiresGameThreadEndOfFrameRecreate() const override;                                                     // 0x140faaeb0 (return false)
	virtual UMaterialInterface* GetMaterial(int32 ElementIndex) const override;                                               // 0x144ae1c50
	virtual void GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials = false) const override; // 0x144ae2130 (shared)
	virtual int32 GetNumMaterials() const override;                                                                           // 0x144ae1ce0 (shared)
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;                                                                // 0x144adf9a0

protected:
	virtual void OnRegister() override;                                                // 0x142e02060 (Super only)
	virtual void OnUnregister() override;                                              // 0x14381ea40 (Super only)
	virtual void CreateRenderState_Concurrent(FRegisterComponentContext* Context) override; // 0x144adf350
	virtual void SendRenderTransform_Concurrent() override;                            // 0x144ae3900 (Super only)
	virtual void SendRenderDynamicData_Concurrent() override;                          // 0x144ae38f0 (Super only)
	virtual void DestroyRenderState_Concurrent() override;                             // 0x144ae05f0

public:
	// Non-reflected members (shipping offsets asserted in the .cpp).
	int32 CurrentMaterialInfoIndex = 0;                  // +0x580
	bool bUseDynamicData = false;                        // +0x584
	FA2InstancedStaticMeshRenderData* RenderData = nullptr; // +0x588
	int32 TotalInstanceCount = 0;                        // +0x590
	float LightingScale = 0.f;                           // +0x594 copied into the count block (+0x28) by UpdateDynamicData 0x144ae44a0 -> VF GLightingScale
};
