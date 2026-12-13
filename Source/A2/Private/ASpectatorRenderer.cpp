// @wip ctor done; BeginPlay 0x145525bf0, EndPlay 0x1450d22f0, Tick 0x1454cd300[22284] not reconstructed yet
// TODO(ida31419 0x14551f820): owned function CHANGED since CL 22284 (0x145496b70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14549e4d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145525bf0): owned function CHANGED since CL 22284 (0x1454a14a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454c7350); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454cc8a0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454cd300); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: ctor 0x14551f820 done 1:1 (mc #47): ticks, not replicated; "EntityRenderer" (UA2EntityRenderer) and "RootComponent"
// NOTE:   (USceneComponent) are created (ANSI names), RootComponent assigned directly (no SetRootComponent call), no mobility set.
// NOTE: Left: BeginPlay 0x145525bf0, EndPlay 0x1450d22f0, Tick 0x1454cd300[22284] (overrides.json).
#include "ASpectatorRenderer.h"
#include "UA2EntityRenderer.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"

// shipping 0x14551f820 (ictor 0x14539a4d0). Default ctor: AActor::AActor() 0x1434e0cc0 is called with `this` only.
ASpectatorRenderer::ASpectatorRenderer()
{
	PrimaryActorTick.bCanEverTick = true; // +0x3A |= 0x02
	bReplicates = false;                  // +0x63 &= ~0x08
	// bIsLocalPlayer (+0x2C0 = 0) and CurrentName (+0x2C8/+0x2D0 = 0) are the member defaults.

	EntityRenderer = CreateDefaultSubobject<UA2EntityRenderer>("EntityRenderer"); // FName(ANSI) 0x141149d20, CDSO 0x1412e33d0
	RootSceneComponent = CreateDefaultSubobject<USceneComponent>("RootComponent");
	RootComponent = RootSceneComponent; // direct store to +0x1A8
}

// 0x14549e4d0[22284]
void ASpectatorRenderer::SetSpectatorTransform(const FReplicatedTransformData& Data)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// 0x1454c7350[22284] (also inlined in ASpectatorCameraManagerPawn::Tick 0x1454cc8a0[22284])
void ASpectatorRenderer::SetSpectatorName(const FString& Name)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// 0x14549e4d0[22284]
void ASpectatorRenderer::SetSpectatorTransform(const FReplicatedTransformData& Data)
{
	SetActorLocationAndRotation(Data.position, Data.rotation, false, nullptr, ETeleportType::None); // K2_SetActorLocationAndRotation
}
// 0x1454c7350[22284] (also inlined in ASpectatorCameraManagerPawn::Tick 0x1454cc8a0[22284])
void ASpectatorRenderer::SetSpectatorName(const FString& Name)
{
	if (NametagComponent != nullptr && !bIsLocalPlayer && Name != CurrentName) // +0x2B0 / +0x2C0 / +0x2C8
	{
		NametagComponent->SetText(FText::FromString(Name)); // 0x141060460 / 0x14381d5f0
		CurrentName = Name;
	}
}
#endif // CL 22284 reference (stubbed)
