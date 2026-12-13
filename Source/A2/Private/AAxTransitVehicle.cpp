// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14555d360): owned function CHANGED since CL 22284 (0x145495de0); re-reconstruct from the 31419 binary
// NOTE: done: ctor (0x14555d360). BeginPlay/Tick slots are AActor defaults (no override).
// NOTE: The subobject names are static FName globals (qword_149C5CF08/0x149d7c8f0). The literal strings come from the cooked
// NOTE: BP_TransitVehicle (TransitVehicleRootComponent / TransitVehicleMeshComponent). The setters were identified with pedis.
#include "AAxTransitVehicle.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"

AAxTransitVehicle::AAxTransitVehicle()
{
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("TransitVehicleRootComponent"));
	RootComponent = Root;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TransitVehicleMeshComponent"));
	MeshComponent->SetupAttachment(Root);
	MeshComponent->SetMobility(EComponentMobility::Movable); // vtable +0x5A8 called with 2
	MeshComponent->SetGenerateOverlapEvents(false);              // 0x143796f90
	MeshComponent->BodyInstance.SetInstanceNotifyRBCollision(false); // 0x143c9df30 (bNotifyRigidBodyCollision)

	bReplicates = true;
	SetReplicatingMovement(true); // 0x143510ad0
}
