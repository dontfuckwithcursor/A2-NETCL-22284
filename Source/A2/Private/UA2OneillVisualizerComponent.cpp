// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 6 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: complete. ctor 0x1453b7f50 (default ctor: FObjectInitializer::Get), BeginPlay slot 118 = 0x144752a70 (jmp to UActorComponent::BeginPlay).
// NOTE: no other overrides in shipping (debug drawing presumably compiled out of the shipping build).
#include "UA2OneillVisualizerComponent.h"

// 0x1453b7f50
UA2OneillVisualizerComponent::UA2OneillVisualizerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bDrawSegments = true;
	bDrawGravityDirection = true;
	bDrawTransitionSlices = true;
	LineSpacing = 5000.f;
	DrawDepthPriorityGroup = SDPG_World;
	SidesColor = FLinearColor(1.f, 1.f, 0.f, 1.f);      // 0x147408cc0
	GravityColor = FLinearColor(0.f, 1.f, 0.f, 1.f);    // 0x147408ca0
	TransitionColor = FLinearColor(1.f, 0.f, 0.f, 1.f); // 0x147408c90
}

// slot 118, 0x144752a70: shared jump thunk to the parent implementation
void UA2OneillVisualizerComponent::BeginPlay()
{
	Super::BeginPlay();
}
