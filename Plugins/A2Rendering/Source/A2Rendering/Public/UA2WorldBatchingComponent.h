// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2RenderingTypes.h"
#include "Components/MeshComponent.h"
#include "UA2WorldBatchingComponent.generated.h"

class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMeshComponent;

// shipping size 0x810
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2RENDERING_API UA2WorldBatchingComponent : public UMeshComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> PreMergedMeshComponent; // 0x0560
	UPROPERTY()
	TArray<FA2WorldBatchingSubMesh> SubMeshes; // 0x0568
	UPROPERTY()
	TArray<TObjectPtr<UMaterialInstanceDynamic>> MIDs; // 0x05E8
	UPROPERTY()
	TObjectPtr<UMaterialInterface> LODColorationMaterial; // 0x0698

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;                                                    // 0x144acff70
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // 0x144ad7b50
	virtual void SendRenderDynamicData_Concurrent() override;                                                                 // 0x144ad6d50
	virtual FBoxSphereBounds CalcBounds(const FTransform& LocalToWorld) const override;                                       // 0x144aca000
	virtual void UpdateBounds() override;                                                                                     // 0x144ad8630
	virtual UMaterialInterface* GetMaterial(int32 ElementIndex) const override;                                               // 0x144ad1a10
	virtual void GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials = false) const override; // 0x144ad2380
	virtual int32 GetNumMaterials() const override;                                                                           // 0x143be8e10
	virtual FPrimitiveSceneProxy* CreateSceneProxy() override;                                                                // 0x144acd6b0
};
