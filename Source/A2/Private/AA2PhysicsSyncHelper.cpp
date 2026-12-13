// @wip ctor done; BeginPlay 0x14302f0a0, Tick 0x1454d9fe0 not reconstructed yet
// TODO(ida31419 0x1454a5830): owned function CHANGED since CL 22284 (0x14540acf0); re-reconstruct from the 31419 binary
// NOTE: ctor 0x1454a5830 done 1:1 (mc #47): no tick, not replicated; "SphereComp" is attached to the (still null) RootComponent,
// NOTE:   then made root; "PropMovement" gets MaxSimulationTimeStep 0.1, MaxSimulationIterations 20, UpdatedComponent = SphereComp,
// NOTE:   bTickWithSubsystem = false. No mobility set.
// NOTE: Left: BeginPlay 0x14302f0a0, Tick 0x1454d9fe0 (overrides.json).
#include "AA2PhysicsSyncHelper.h"
#include "UPropMovementComponent.h"
#include "Components/SphereComponent.h"

// shipping 0x1454a5830 (ictor 0x145326450). Default ctor: AActor::AActor() 0x1434e0cc0 is called with `this` only.
AA2PhysicsSyncHelper::AA2PhysicsSyncHelper()
{
	PrimaryActorTick.bCanEverTick = false; // +0x3A &= ~0x02
	bReplicates = false;                   // +0x63 &= ~0x08

	SphereComp = CreateDefaultSubobject<USphereComponent>("SphereComp"); // FName(ANSI) 0x141149d20, CDSO 0x1412e33d0
	SphereComp->SetupAttachment(RootComponent);                          // 0x1437e2330, parent = this+0x1A8 (null here), NAME_None
	SetRootComponent(SphereComp);                                        // 0x143510cc0

	PropMovement = CreateDefaultSubobject<UPropMovementComponent>("PropMovement");
	PropMovement->MaxSimulationTimeStep = 0.1f;          // +0x604 = 0x3DCCCCCD
	PropMovement->MaxSimulationIterations = 20;          // +0x608 = 0x14
	PropMovement->SetUpdatedComponent(SphereComp);       // vslot 156 (+0x4E0)
	PropMovement->bTickWithSubsystem = false;            // +0x120 = 0
}
