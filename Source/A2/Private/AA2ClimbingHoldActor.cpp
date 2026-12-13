// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145314140): owned function CHANGED since CL 22284 (0x1452dec70); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x1454e3720), GetCosmeticLoadout, SetBatchedClimbingHoldColor (impl 0x145510410).
// NOTE: GetCosmeticLoadout's exec thunk calls the IA2CosmeticInterface virtual (interface subobject +0x298, vtable slot 2).
// NOTE: Verified: vtable 0x14852d0c8 slot 2 = 0x141029f30 `mov rax,[rcx+8]; ret` -> this+0x298+8 = +0x2A0 = CosmeticLoadout.
#include "AA2ClimbingHoldActor.h"
#include "UA2CosmeticLoadout.h"
#include "Components/StaticMeshComponent.h"

AA2ClimbingHoldActor::AA2ClimbingHoldActor()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;

	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	SetRootComponent(StaticMeshComponent);
	CosmeticLoadout = CreateDefaultSubobject<UA2CosmeticLoadout>(TEXT("CosmeticLoadout"));
}
// native thunk 0x145314140 (calls the IA2CosmeticInterface virtual)
UA2CosmeticLoadout* AA2ClimbingHoldActor::GetCosmeticLoadout() const
{
	return CosmeticLoadout;
}

// native thunk 0x1453156a0, impl 0x145510410
void AA2ClimbingHoldActor::SetBatchedClimbingHoldColor(const FLinearColor& Color)
{
	CosmeticLoadout->SetMaterialVector4ParameterWithLinearColor(EA2CosmeticMaterialVec4Param::BaseColor, Color);
}

