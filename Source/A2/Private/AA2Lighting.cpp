// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 6 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=offsets).
// NOTE: done: ctor (0x1454e3d60). BeginPlay/EndPlay/Tick/GetLifetimeReplicatedProps slots are AActor defaults (no override).
#include "AA2Lighting.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/PostProcessComponent.h"

AA2Lighting::AA2Lighting()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bAllowTickOnDedicatedServer = false;

	ExponentialHeightFogComponent = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Exponential Height Fog"));
	WholeWorldPostProcessComponent = CreateDefaultSubobject<UPostProcessComponent>(TEXT("Whole World Post Process Component"));
}
