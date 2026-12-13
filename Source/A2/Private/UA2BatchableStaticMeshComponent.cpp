// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145465bf0): owned function CHANGED since CL 22284 (0x1453d74a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dc280); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453e7ac0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145413b90); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done (bin1 #13): SetAnimationAttachment 0x1453dc280[22284], ClearAnimationAttachment 0x1453e7ac0[22284] (+ members +0x5F8/+0x5FC).
// NOTE: Done (mc #37): ctor 0x145465bf0 (ictor 0x14530e2c0 passes the initializer through to UStaticMeshComponent ctor 0x1437fa480),
// NOTE:   GetCosmeticLoadout: exec thunk 0x144bfed90 calls IA2CosmeticInterface slot 2; this class's I-vtable 0x148525ae8 (+0x5E0)
// NOTE:   slot 2 = 0x141029f30 `mov rax,[rcx+8]` -> +0x5E8 = CosmeticLoadout. Layout asserted below.
#include "UA2BatchableStaticMeshComponent.h"
#include "UA2AnimationSubsystem.h"
#include "UA2CosmeticLoadout.h"
#include "Engine/World.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, CosmeticLoadout) == 0x5F8, "shipping +0x5F8");
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, AnimationSubsystem) == 0x600, "shipping +0x600");
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, AnimationInstanceId) == 0x608, "shipping +0x608");
static_assert(STRUCT_OFFSET(UA2BatchableStaticMeshComponent, AnimationSocketName) == 0x60C, "shipping +0x60C");
#endif
// 0x145465bf0. Member defaults (+0x5E8/+0x5F0 null, +0x5F8 -1, +0x5FC NAME_None) are the header initializers.
UA2BatchableStaticMeshComponent::UA2BatchableStaticMeshComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>("A2CosmeticLoadout"); // ANSI name 0x14855ce68[22284], 0x1412e33d0
}
// native thunk 0x144bfed90 (IA2CosmeticInterface slot 2 = 0x141029f30)
UA2CosmeticLoadout* UA2BatchableStaticMeshComponent::GetCosmeticLoadout() const
{
	return CosmeticLoadout;
}


// 0x1453dc280[22284]. GetWorld() is the inlined UActorComponent::GetWorld (WorldPrivate +0xA0, else GetWorld_Uncached);
// 0x145461320 = UWorld::GetSubsystem<UA2AnimationSubsystem> (World +0x838, no null check on the world).
void UA2BatchableStaticMeshComponent::SetAnimationAttachment(int32 InInstanceId, FName InSocketName)
{
	if (AnimationSubsystem == nullptr)
	{
		AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
	}
	AnimationInstanceId = InInstanceId; // +0x5F8
	AnimationSocketName = InSocketName; // +0x5FC
}
// 0x1453e7ac0[22284]
void UA2BatchableStaticMeshComponent::ClearAnimationAttachment()
{
	AnimationInstanceId = -1;
	AnimationSocketName = NAME_None;
}