// @reconstructed
// NOTE: CL 31419: carried from the CL 22284 reconstruction; all 4 owned/cited functions match (EXACT/SHIFTED, A2_31419/funcmap) and reflected members are unchanged (refl=same).
// NOTE: done: ctor. BeginPlay/Tick slots are plain Super jump thunks (not declared).
#include "AAModuleParent.h"
#include "Components/CapsuleComponent.h"

// ctor 0x144746f10 (default ctor)
AAModuleParent::AAModuleParent()
{
	PrimaryActorTick.bCanEverTick = true;

	UCapsuleComponent* Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CollisionCylinder"));
	Capsule->InitCapsuleSize(30.0f, 80.0f); // shipping writes CapsuleRadius=30, CapsuleHalfHeight=80 directly
	Capsule->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Capsule->SetCollisionResponseToAllChannels(ECR_Ignore);
	RootComponent = Capsule;
}
