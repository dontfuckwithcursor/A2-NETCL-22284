// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145458710): cited-game function CHANGED since CL 22284 (0x1453f9190); re-reconstruct from the 31419 binary
// NOTE: Done: ctor (0x14534aba0: only vtables + the +0x40 array, nothing to write), Tick (0x145458710), GetStatId (0x140fc6070 = shared
// NOTE:   "return {}" body; RETURN_QUICK_DECLARE_CYCLE_STAT compiles to that with stats off). Initialize/Deinitialize are the USubsystem bodies.
// NOTE: Correction to vtables.json/brief: "slot 95" of the primary vtable is really slot 0 of the FTickableGameObject vtable at +0x30
// NOTE:   (0x148592428 sits right after the 95-slot primary vtable), i.e. Tick.
// NOTE: Cross-owner (Theo-approved): UAxTextRenderComponent::bCulledByTextRenderer (+0x57A).
// NOTE: Left: whoever adds/removes entries of TextRenderComponents (presumably UAxTextRenderComponent when bShouldRegisterWithTextRendererSubsystem).
#include "UA2TextRendererSubsystem.h"
#include "UAxTextRenderComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Pawn.h"

TStatId UA2TextRendererSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UA2TextRendererSubsystem, STATGROUP_Tickables);
}

void UA2TextRendererSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC == nullptr || PC->GetPawn() == nullptr)
	{
		return;
	}
	const USceneComponent* ViewRoot = PC->GetPawn()->GetRootComponent();
	const FVector ViewLocation = ViewRoot ? ViewRoot->GetComponentLocation() : FVector::ZeroVector;

	for (int32 Index = 0; Index < TextRenderComponents.Num(); ++Index)
	{
		UAxTextRenderComponent* Component = TextRenderComponents[Index];
		if (Component == nullptr)
		{
			continue;
		}
		const FVector ToViewer = ViewLocation - Component->GetComponentLocation();
		const float CullDistanceSq = Component->RenderCullDistanceInMeters * Component->RenderCullDistanceInMeters * 10000.0f;
		bool bCulled;
		if ((float)ToViewer.SizeSquared() > CullDistanceSq)
		{
			bCulled = true;
		}
		else
		{
			bCulled = FVector::DotProduct(ToViewer, Component->GetForwardVector()) <= 0.0;
		}
		if (Component->bCulledByTextRenderer != bCulled)
		{
			// 0x1437e13f0 = SetVisibility(bool, EVisibilityPropagation::DirtyOnly) == bool API with bPropagateToChildren = false
			Component->SetVisibility(!bCulled, false);
			Component->bCulledByTextRenderer = bCulled;
		}
	}
}
