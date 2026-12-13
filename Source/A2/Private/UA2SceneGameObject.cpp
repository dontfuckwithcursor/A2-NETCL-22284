// @wip (CL 31419 delta)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453db840); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453eacd0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145482220): cited-game function CHANGED since CL 22284 (0x1453f33a0); re-reconstruct from the 31419 binary
// NOTE: (mc #60) Done: ctor 0x1454664a0, GetInstanceTransform 0x1453eacd0[22284].
// NOTE: The animated-attachment branch of the batchable matrix 0x1453db840[22284] uses UA2AnimationSubsystem::GetSocketMatrix (0x1453c7950).
#include "UA2SceneGameObject.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2AnimationSubsystem.h"
#include "Components/StaticMeshComponent.h"

// Shipping layout; editor builds grow UObject (case-preserving FName), as in the other A2 classes.
#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Owner) == 0x28, "UA2SceneGameObject::Owner (shipping +0x28)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Mesh) == 0x30, "UA2SceneGameObject::Mesh (shipping +0x30)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, CosmeticLoadout) == 0x38, "UA2SceneGameObject::CosmeticLoadout (shipping +0x38)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Renderer) == 0x40, "UA2SceneGameObject::Renderer (shipping +0x40)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, NumLODs) == 0x48, "UA2SceneGameObject::NumLODs (shipping +0x48)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, Unknown4C) == 0x4C, "UA2SceneGameObject::Unknown4C (shipping +0x4C)");
static_assert(STRUCT_OFFSET(UA2SceneGameObject, bVisibleThisFrame) == 0x50, "UA2SceneGameObject::bVisibleThisFrame (shipping +0x50)");
static_assert(sizeof(UA2SceneGameObject) == 0x58, "UA2SceneGameObject shipping size 0x58");
#endif

// 0x1454664a0: resets the two weak pointers at +0x28/+0x30 (FWeakObjectPtr assign), zeroes +0x38..+0x4F
// and clears +0x50. All of that is the members' default initialisation.
UA2SceneGameObject::UA2SceneGameObject()
{
}

// 0x1453db840[22284]: non-virtual UA2BatchableStaticMeshComponent member returning an FMatrix (rcx = component, rdx = return slot). It is not
// declared on that class (owner: UA2BatchableStaticMeshComponent.h), so it is reproduced here; also called by
// UA2GameObjectSceneManagerComponent::TickComponent.
FMatrix A2GetBatchableStaticMeshMatrix(UA2BatchableStaticMeshComponent* Component)
{
	if (Component->AnimationInstanceId != -1 && !Component->AnimationSocketName.IsNone())
	{
		FMatrix Result;
		Component->AnimationSubsystem->GetSocketMatrix(Component->AnimationInstanceId, Component->AnimationSocketName, 0, Result); // 0x1453c7950 (+0x5F0)
		return Result;
	}
	return Component->GetComponentTransform().ToMatrixWithScale();
}

// 0x1453eacd0[22284]
FMatrix44f UA2SceneGameObject::GetInstanceTransform() const
{
	if (UA2BatchableStaticMeshComponent* Batchable = Cast<UA2BatchableStaticMeshComponent>(Mesh.Get()))
	{
		return FMatrix44f(A2GetBatchableStaticMeshMatrix(Batchable)); // 0x1453db840[22284]
	}
	return FMatrix44f(Mesh.Get()->GetComponentTransform().ToMatrixWithScale());
}
