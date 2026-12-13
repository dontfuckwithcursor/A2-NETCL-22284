// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14542d0b0): owned function CHANGED since CL 22284 (0x1453d6770); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14544fe00): owned function CHANGED since CL 22284 (0x1453f4bb0); re-reconstruct from the 31419 binary
// NOTE: Complete (ctor setters: SetGenerateOverlapEvents 0x143796f90, profile NAME_NoCollision 0x149b1ac70). SetActorVisibility/SetActorHiddenInGame combine an
// NOTE:   external "visible" flag (+0x298) with the requested hidden state (+0x299) and (un)register the mesh with the game-object
// NOTE:   scene manager when bCanEverBatch. TryCollectBoost fails when the pawn's boost is already >= 1.0.
#include "ABoostPickup.h"
#include "AVRPawn.h"
#include "UBasicBoostComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"

// ctor 0x14542d0b0 (default ctor)
ABoostPickup::ABoostPickup()
{
	PrimaryActorTick.bCanEverTick = false;
	PrimaryActorTick.bStartWithTickEnabled = false;
	bActorVisible = true;
	bHiddenRequested = true;
	BoostGiven = 1.0f;
	bCanEverBatch = true;
	CooldownDelay = 10.0f;

	mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CollectableMesh"));
	RootComponent = mesh;
	mesh->SetGenerateOverlapEvents(false); // 0x143796f90
	// qword_149A00640 = NAME_NoCollision (UCollisionProfile::NoCollision_ProfileName)
	mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName, true);
}

// slot 108 AActor::SetActorHiddenInGame, 0x14544fe00
void ABoostPickup::SetActorHiddenInGame(bool bNewHidden)
{
	bHiddenRequested = bNewHidden;
	const bool bShouldHide = bNewHidden || !bActorVisible;
	if (IsHidden() != bShouldHide)
	{
		Super::SetActorHiddenInGame(bShouldHide);
		if (bCanEverBatch)
		{
			if (bShouldHide)
			{
				UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(mesh);
			}
			else
			{
				UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(mesh, true);
			}
		}
	}
}

// native thunk 0x145364950, impl 0x14544fff0
void ABoostPickup::SetActorVisibility(const bool bNewVisibility)
{
	bActorVisible = bNewVisibility;
	SetActorHiddenInGame(bHiddenRequested);
}

// native thunk 0x145365780, impl 0x14545a9b0
bool ABoostPickup::TryCollectBoost(AVRPawn* Player)
{
	if (Player->BoostComponent->GetCurrentEnergy() >= 1.0f)
	{
		return false;
	}
	Player->BoostComponent->AddEnergy(BoostGiven, false);
	return true;
}
