// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 7 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: done: ctor (0x1453df4c0), BeginPlay (slot 114, 0x14302f0a0) and Tick (slot 158, 0x143039f30): both are jmp thunks to the
// NOTE:   AActor versions. The vtable 0x148535740 is ICF-folded with AForcefield's (IDA names it AAxTransitHandle_VFT).
#include "AA2DiscInteractionDebug.h"
#include "Components/SceneComponent.h"
#include "Components/TextRenderComponent.h"

AA2DiscInteractionDebug::AA2DiscInteractionDebug()
{
	PrimaryActorTick.bCanEverTick = false;

	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComp"));
	SetRootComponent(RootComp);

	text = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Text"));
	text->SetupAttachment(RootComponent);
}

// slot 114, 0x14302f0a0 (jmp AActor::BeginPlay 0x1434e8890)
void AA2DiscInteractionDebug::BeginPlay()
{
	Super::BeginPlay();
}

// slot 158, 0x143039f30 (jmp AActor::Tick 0x143511db0)
void AA2DiscInteractionDebug::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
