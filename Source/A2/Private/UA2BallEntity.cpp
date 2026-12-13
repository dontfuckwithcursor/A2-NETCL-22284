// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x1453b7d30): owned function CHANGED since CL 22284 (0x14535f9f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453792f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145379aa0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x14537c650); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454824b0): cited-game function CHANGED since CL 22284 (0x1453f3780); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145492c70): cited-game function CHANGED since CL 22284 (0x145404900); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145485ba0): cited-game function CHANGED since CL 22284 (0x145441ed0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14545ccb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454619f0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor 0x1453b7d30, BeginPlay 0x1453ba280, TickComponent 0x14537c650[22284] (parent only). No UFUNCTIONs.
// NOTE: Findings: AActor vtable +1776 (slot 222) = FindComponentByClass.
#include "UA2BallEntity.h"
#include "UA2EntityRenderer.h"
#include "ABallRenderer.h"
#include "ADiscEntity.h"
#include "UA2BatchableStaticMeshComponent.h"
#include "UPropMovementComponent.h"
#include "UA2GameObjectSceneManagerComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/Actor.h"

// ctor 0x1453b7d30 (default ctor via FObjectInitializer::Get)
UA2BallEntity::UA2BallEntity()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

// slot 118, 0x1453ba280
void UA2BallEntity::BeginPlay()
{
	Super::BeginPlay(); // 0x14546d4a0
	// CL 31419: cache the spawned ball renderer and apply this entity's draw distance to its meshes
	if (renderer != nullptr) // +0xB8
	{
		BallRenderer = Cast<ABallRenderer>(renderer->GetOwner()); // +0xD8
		if (BallRenderer != nullptr)
		{
			if (BallRenderer->BallMeshComponent != nullptr) // +0x2F8
			{
				BallRenderer->BallMeshComponent->SetCullDistance(MaxDrawDistance); // 0x143796410, +0x11C
			}
			if (IsValid(BallRenderer->OutlineMeshComponent)) // +0x300
			{
				BallRenderer->OutlineMeshComponent->SetCullDistance(MaxDrawDistance);
			}
		}
	}
	GetWorld(); // shipping calls GetWorld() here and discards the result

	AActor* Owner = GetOwner();
	bNonReflected_100 = false; // shipping +0x120
	PropMovement = Owner->FindComponentByClass<UPropMovementComponent>(); // +0xE0
	PropMovementComponent = PropMovement; // TODO(31419 layout): the native 22284 copy, still read by the 22284-era code in this file
	if (!bNonReflected_100)
	{
		BallMeshComponent = GetOwner()->FindComponentByClass<UA2BatchableStaticMeshComponent>(); // +0xF0
	}
	DiscEntity = Cast<ADiscEntity>(GetOwner()); // +0xE8
	InitialOwnerLocation = GetOwner()->GetActorLocation(); // +0x100
}

// slot 121, 0x14537c650[22284] (thunk to parent)
void UA2BallEntity::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
}

// shipping 0x1453792f0[22284] (called with true by ABallSimManager 0x14545ccb0[22284], false by 0x1454619f0[22284])
void UA2BallEntity::SetInBallSim(bool bInSim)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// shipping 0x145379aa0[22284]
void UA2BallEntity::AddRenderOffset(bool bStartInterpolation, const FVector& Offset)
{
	if (bNonReflected_100 || renderer == nullptr) // +0x100, +0xB8
	{
		return;
	}
	AActor* RendererActor = renderer->GetOwner();
	const USceneComponent* Root = GetOwner()->GetRootComponent();
	if (bStartInterpolation)
	{
		NonReflected_E0[1] = true; // +0xE1
	}
	if (!NonReflected_E0[1])
	{
		RendererActor->SetActorTransform(Root != nullptr ? Root->GetComponentTransform() : FTransform::Identity);
	}
	else
	{
		RendererActor->AddActorWorldOffset(Offset); // 0x1434f3f70[22284]
		const FVector BallLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector;
		const FVector Eased = FMath::VInterpTo(RendererActor->GetActorLocation(), BallLocation, 0.011112f, 10.0f); // dword 0x14a553aec[22284], flt 0x1473c706c[22284]
		RendererActor->SetActorLocationAndRotation(Eased, Root != nullptr ? Root->GetComponentRotation() : FRotator::ZeroRotator);
		if ((RendererActor->GetActorLocation() - BallLocation).Size() < 0.1000000014901161)
		{
			NonReflected_E0[1] = false;
		}
	}
	InitialOwnerLocation = Root != nullptr ? Root->GetComponentLocation() : FVector::ZeroVector; // +0xE8
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// shipping 0x1453792f0[22284] (called with true by ABallSimManager 0x14545ccb0[22284], false by 0x1454619f0[22284])
void UA2BallEntity::SetInBallSim(bool bInSim)
{
	if (bNonReflected_100)
	{
		NonReflected_E0[0] = bInSim;
		return;
	}
	if (bInSim)
	{
		SpawnRenderer(); // 0x145485ba0
	}
	else
	{
		DestroyRenderer(); // 0x145476980
	}
	GetOwner()->GetRootComponent()->SetVisibility(!bInSim); // 0x1437e13f0
	if (bInSim)
	{
		UA2GameObjectSceneManagerComponent::UnregisterGameObjectNoManager(BallMeshComponent); // 0x145492c70
		NonReflected_E0[0] = true;
	}
	else
	{
		UA2GameObjectSceneManagerComponent::RegisterGameObjectNoManager(BallMeshComponent, true); // 0x1454824b0
		NonReflected_E0[0] = false;
	}
}
#endif // CL 22284 reference (stubbed)
