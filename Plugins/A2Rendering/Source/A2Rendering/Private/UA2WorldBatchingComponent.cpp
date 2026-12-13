// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1451d1a00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144acd6b0): owned function CHANGED since CL 22284 (0x1451d7c30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x144acff70): owned function CHANGED since CL 22284 (0x1451da1c0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: The vtable is correct for this class (vtcheck OK). Reconstructed: EndPlay, TickComponent, CalcBounds, UpdateBounds, GetMaterial, GetUsedMaterials, GetNumMaterials.
// NOTE: TODO: the ctor 0x1451d1a00[22284] (large native state: 4 sparse sets/maps at +0x590..+0x750, a critical section at +0x7C0, tick flags), CreateSceneProxy (0x144acd6b0, 0x402 bytes),
// NOTE:   and the two render-data pushes in SendRenderDynamicData_Concurrent. CreateRenderState_Concurrent, BeginPlay and GetStreamingRenderAssetInfo are pure engine thunks, so they are not overridden.
// NOTE: Finding: EndPlay calls ConditionalBeginDestroy on every MID and then on the owning actor (+0x98).
#include "UA2WorldBatchingComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Actor.h"

// 0x144acff70
void UA2WorldBatchingComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	for (UMaterialInstanceDynamic* MID : MIDs)
	{
		MID->ConditionalBeginDestroy();
	}
	GetOwner()->ConditionalBeginDestroy();
}

// 0x144ad7b50
void UA2WorldBatchingComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	MarkRenderDynamicDataDirty();
}

// 0x144ad6d50
void UA2WorldBatchingComponent::SendRenderDynamicData_Concurrent()
{
	Super::SendRenderDynamicData_Concurrent();
	// TODO(ida 0x144ad4db0): push batch instance data to the scene proxy.
	// TODO(ida 0x144ad9b80): second render-thread update (not identified).
}

// 0x144aca000: the batch is unbounded (extent 1e8 on every axis).
FBoxSphereBounds UA2WorldBatchingComponent::CalcBounds(const FTransform& LocalToWorld) const
{
	const FVector Extent(1.0e8);
	return FBoxSphereBounds(FVector::ZeroVector, Extent, Extent.Size());
}

// 0x144ad8630
void UA2WorldBatchingComponent::UpdateBounds()
{
	Bounds = CalcBounds(FTransform::Identity); // shipping passes a global identity transform
}

// 0x144ad1a10 (shipping does no bounds check)
UMaterialInterface* UA2WorldBatchingComponent::GetMaterial(int32 ElementIndex) const
{
	return MIDs[ElementIndex];
}

// 0x144ad2380
void UA2WorldBatchingComponent::GetUsedMaterials(TArray<UMaterialInterface*>& OutMaterials, bool bGetDebugMaterials) const
{
	for (UMaterialInstanceDynamic* MID : MIDs)
	{
		OutMaterials.Add(MID);
	}
}

// 0x143be8e10
int32 UA2WorldBatchingComponent::GetNumMaterials() const
{
	return MIDs.Num();
}

// 0x144acd6b0
FPrimitiveSceneProxy* UA2WorldBatchingComponent::CreateSceneProxy()
{
	// TODO(ida 0x144acd6b0): builds the batching scene proxy (0x402-byte function). Until then this returns no proxy, so nothing is rendered.
	return Super::CreateSceneProxy();
}
