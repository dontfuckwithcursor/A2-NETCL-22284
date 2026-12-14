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
#include "UA2RollbackProp.h"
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

// shipping 0x1453cdd80 (CL 31419; called with true by ABallSimManager::CreateOrUpdateSimulation 0x1454ee790, false by RemoveSimulation
// 0x1454f3650): only the flag is stored now; the 22284 renderer swap (0x1453792f0[22284]) is no longer done here.
void UA2BallEntity::SetInBallSim(bool bInSim)
{
	NonReflected_E0[0] = bInSim; // +0xF8 in CL 31419
}

// shipping 0x1453ce0a0 (CL 31419, same body as 0x145379aa0[22284])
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

// CL 31419 0x1453cc430
bool UA2BallEntity::NeedsRendererUpdate() const
{
	return BallRenderer == nullptr || !DiscEntity->IsHidden() || DiscEntity->IsHidden() != BallRenderer->LatestData.bActorHidden; // +0xD8, +0xE8 (+0x64 bit 7), +0x2E1
}

// CL 31419 0x1453b9220
void UA2BallEntity::UpdateBallRenderer(float Alpha, bool bMove)
{
	if (BallRenderer == nullptr) // +0xD8
	{
		return;
	}
	FBallRendererData Data; // zeroed
	Data.Position = FVector::ZeroVector;
	Data.Rotation = FQuat(0.0, 0.0, 0.0, 0.0);
	if (bMove)
	{
		const UA2RollbackProp* Rollback = DiscEntity->RollbackProp; // +0x5A0
		const USceneComponent* DiscRoot = DiscEntity->GetRootComponent();
		const FVector DiscLocation = DiscRoot != nullptr ? DiscRoot->GetComponentLocation() : FVector::ZeroVector;
		const FQuat DiscRotation = DiscRoot != nullptr ? DiscRoot->GetComponentQuat() : FQuat::Identity;
		const int32 NumStates = Rollback->PastStates.Num(); // +0x1D8
		if (NumStates < 4)
		{
			Data.Position = FMath::Lerp(Rollback->LastSimPosition, DiscLocation, (double)Alpha); // +0x190
		}
		else
		{
			Data.Position = FMath::Lerp(FVector(Rollback->PastStates[NumStates - 2].Position), FVector(Rollback->PastStates[NumStates - 1].Position), (double)Alpha);
		}
		Data.Rotation = FQuat::Slerp(Rollback->LastSimRotation, DiscRotation, (double)Alpha); // +0x1B0, 0x1410b1870 (normalized)
		if (NumStates >= 4 && NonReflected_E0[1]) // +0xD0: easing back after a render offset
		{
			static constexpr double Step = 0.011112;
			const float DeltaTime = GetWorld()->DeltaTimeSeconds; // +0x6E4
			const float Back = FMath::Clamp((float)(Alpha * Step) - (float)Step, -(float)Step, 0.f);
			float Time = Back - DeltaTime;
			int32 FramesBack = 0;
			if (Time < -Step)
			{
				while (true)
				{
					++FramesBack;
					Time = (float)(Time + Step);
					if (FramesBack >= 3)
					{
						UE_LOG(LogTemp, Warning, TEXT("break out of FramesToGoBackLoop")); // record 0x148653d58 (A2BallEntity.cpp)
						break;
					}
					if (Time >= -Step)
					{
						break;
					}
				}
			}
			const float Fraction = FMath::Clamp((float)((Time - -Step) * 89.992805), 0.f, 1.f);
			const int32 Newer = NumStates - 1 - FramesBack;
			const FVector Then = FMath::Lerp(FVector(Rollback->PastStates[Newer - 1].Position), FVector(Rollback->PastStates[Newer].Position), (double)Fraction);
			const FVector Offset = Data.Position - Then;
			const USceneComponent* RendererRoot = BallRenderer->GetRootComponent();
			const FVector RendererLocation = RendererRoot != nullptr ? RendererRoot->GetComponentLocation() : FVector::ZeroVector;
			const FVector Target = Data.Position;
			Data.Position = FMath::VInterpTo(RendererLocation + Offset, Target, DeltaTime, 15.0f); // 0x1410b4700
			if ((Data.Position - Target).SizeSquared() < 1.0)
			{
				NonReflected_E0[1] = false;
			}
		}
	}
	Data.bOutlineEnabled = DiscEntity->bOutlineVisible;     // +0x305
	Data.bActorHidden = DiscEntity->IsHidden();             // +0x64 bit 7
	Data.CalculatedScale = DiscEntity->CalculatedScale;     // +0x308
	BallRenderer->ApplyRenderData(Data, bMove); // 0x145523bd0
}
