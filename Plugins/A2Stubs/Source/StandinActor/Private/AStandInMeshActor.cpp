// @reconstructed A2 fork reconstruction: shipping ctor 0x1457ecd60 (StaticMeshComponent0 default subobject)
// NOTE: vtable sweep: slot 33 (0x1457edf50, jmp 0x1412ea170) and slot 178 (0x1452a9d70, jmp AActor 0x143501f10) are 5-byte Super
// NOTE:   forwarders (the parent vtable 0x147759658 holds the same targets): source-level overrides that only call Super; nothing to add.
#include "AStandInMeshActor.h"


#include "UObject/LinkerLoad.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/CollisionProfile.h"

// A2 fork reconstruction: shipping AStandInMeshActor ctor 0x1457ecd60. Cooked StandInMeshActor instances own
// "StaticMeshComponent0" with archetype Default__StandInMeshActor.StaticMeshComponent0; without it the component is dropped on load.
AStandInMeshActor::AStandInMeshActor(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SetCanBeDamaged(false);                                                                          // 0x14350ec70(this, 0)
	StaticMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMeshComponent0")); // 0x1412e33d0
	StaticMeshComponent->SetCollisionProfileName(UCollisionProfile::BlockAll_ProfileName, true);     // vfunc +0x738, FName "BlockAll"
	StaticMeshComponent->Mobility = EComponentMobility::Static;                                      // +0x193 = 0
	StaticMeshComponent->SetGenerateOverlapEvents(false);                                            // 0x143796f90, +0x25a bit 3
	StaticMeshComponent->CastShadow = false;                                                         // +0x25c &= 0x7f
	StaticMeshComponent->bCastStaticShadow = false;                                                  // +0x25d &= 0xdf
	StaticMeshComponent->bCastDynamicShadow = false;                                                 // +0x25d &= 0xef
	StaticMeshComponent->bAllowCullDistanceVolume = false;                                           // +0x25b &= 0xfe
	RootComponent = StaticMeshComponent;                                                             // +0x1a8
}
void AStandInMeshActor::Serialize(FArchive& Ar)
{
	Super::Serialize(Ar);
	FLinkerLoad* Linker = GetLinker();
	if (Ar.IsLoading() && Linker && Ar.GetLinker() == static_cast<FLinker*>(Linker) && Linker->ExportMap.IsValidIndex(GetLinkerIndex()))
	{
		const FObjectExport& Export = Linker->ExportMap[GetLinkerIndex()];
		const int64 End = Export.SerialOffset + Export.SerialSize;
		if (Ar.Tell() < End)
		{
			Ar.Seek(End);
		}
	}
}

// slot 197, 0x1457edba0
FBox AStandInMeshActor::GetComponentsBoundingBox(bool bNonColliding, bool bIncludeFromChildActors) const
{
	FBox Box = Super::GetComponentsBoundingBox(bNonColliding, bIncludeFromChildActors); // 0x1434f7bb0
	if (Box.GetVolume() == 0.0)
	{
		Box = FBox(ForceInit); // a zero-volume box is reset (Min = Max = 0, invalid)
	}
	if (!bNonColliding || StaticMeshComponent == nullptr || StaticMeshComponent->GetStaticMesh() == nullptr) // +0x298 -> mesh +0x560
	{
		return Box;
	}
	// the mesh's local extent, centered on the box center
	const FBoxSphereBounds MeshBounds = StaticMeshComponent->GetStaticMesh()->GetBounds();
	const FVector Center = (Box.Min + Box.Max) * 0.5;
	const FBox MeshBox(Center - MeshBounds.BoxExtent, Center + MeshBounds.BoxExtent);
	return Box.IsValid ? Box + MeshBox : MeshBox;
}
