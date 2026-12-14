// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14555fed0): owned function CHANGED since CL 22284 (0x145499c40); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454a2340); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1454aa2c0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556c890): cited-game function CHANGED since CL 22284 (0x1454acb30); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556e530): cited-game function CHANGED since CL 22284 (0x1454aebb0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14556e580): cited-game function CHANGED since CL 22284 (0x1454aec00); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145577d10): cited-game function CHANGED since CL 22284 (0x1454ba150); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145581d20): cited-game function CHANGED since CL 22284 (0x1454c4e60); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145585fe0): cited-game function CHANGED since CL 22284 (0x1454c9f80); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: done: ctor (0x14555fed0), GetLifetimeReplicatedProps (push-based, 0x14556e950), BeginPlay (0x1454a2340[22284]),
// NOTE: EndPlay (0x1454aa2c0[22284]; shipping does NOT call Super::EndPlay), all 7 UFUNCTIONs.
// NOTE: The four conveyor/climb queries forward to TFunction members at +0x2E0/+0x320/+0x360/+0x3A0 (64 bytes each).
// NOTE: Ctor bit sets: +0x42 bit1 = PrimaryComponentTick.bCanEverTick=false; +0x191 |= 0x60 = bUseAttachParentBound and
// NOTE: bComputeFastLocalBounds. Unknown float at +0x3E0 defaults to -1.
#include "UGrabbableComponent.h"
#include "Net/UnrealNetwork.h"
#include "Net/Core/PushModel/PushModel.h"
#include "UGrabComponent.h"
#include "URollbackGrabberRef.h"
#include "AVRPawn.h"
#include "AVRPlayerController.h"

// ctor 0x14555fed0 (FObjectInitializer::Get -> default ctor)
UGrabbableComponent::UGrabbableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bUseAttachParentBound = true;
	bComputeFastLocalBounds = true;
	ClimbableMaxPushOffSpeed = 300.f;
	bAllowOverrideGrab = false;
	bGrabbedByLeftHand = false;
	bGrabbedByPlayer = 0;
	bIsMineLocally = false;
	Grabber = nullptr;
	GrabBubbleRadius = 32.f;
	InterpSpeed = 20.f;
	MaxOverrideLocalOwnerPingSeconds = 0.5f;
	UnknownFloat3E0 = -1.f;
	SetIsReplicatedByDefault(true);
}
// slot 62, 0x14556e950
void UGrabbableComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UGrabbableComponent, bAllowPaddling);
	DOREPLIFETIME(UGrabbableComponent, bIsFrozen);
	DOREPLIFETIME(UGrabbableComponent, bDisableGrabbing);

	FDoRepLifetimeParams Params;
	Params.bIsPushBased = true;
	DOREPLIFETIME_WITH_PARAMS_FAST(UGrabbableComponent, bIsFrozen, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UGrabbableComponent, bDisableGrabbing, Params);
	DOREPLIFETIME_WITH_PARAMS_FAST(UGrabbableComponent, bAllowPaddling, Params);
}

// slot 118, 0x1454a2340[22284]
void UGrabbableComponent::BeginPlay()
{
	Super::BeginPlay();
	if (bIsClimbable)
	{
		SetIsReplicated(false);
	}
}
// slot 119, 0x1454aa2c0[22284]
void UGrabbableComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	// NOTE: no Super::EndPlay call in shipping.
	if (Grabber)
	{
		Grabber->ReleaseGrabbed(false);
		OnReleased.Broadcast(Grabber);
	}
}
// native thunk 0x14537a360, impl 0x14556c890
FVector UGrabbableComponent::GetConveyorVelocity(const FVector& Pos, const FVector& PlayerVelocity) const
{
	if (ConveyorVelocityFunc)
	{
		return ConveyorVelocityFunc(Pos, PlayerVelocity);
	}
	return FVector::ZeroVector;
}

// native thunk 0x14537a470, impl 0x14556e530
bool UGrabbableComponent::GetIsConveyorGrindRail() const
{
	if (!IsConveyorGrindRailFunc)
	{
		return false;
	}
	return IsConveyorGrindRailFunc();
}

// native thunk 0x14537a4a0, impl 0x14556e580
bool UGrabbableComponent::GetIsGrabConveyor() const
{
	if (!IsGrabConveyorFunc)
	{
		return false;
	}
	return IsGrabConveyorFunc();
}

// native thunk 0x14537af50, impl 0x145577d10
void UGrabbableComponent::OnRep_DisableGrabbing()
{
	if (bDisableGrabbing)
	{
		if (UGrabComponent* GrabComp = Grabber)
		{
			GrabComp->ReleaseGrabbed(true);
			if (GrabComp->Pawn->vrController)
			{
				GrabComp->Pawn->vrController->PlayHapticEffect(GrabComp->hapticForceRelease, GrabComp->isLeftHand ? EControllerHand::Left : EControllerHand::Right, 1.f, false);
				GrabComp->Pawn->GripBroken(GrabComp->isLeftHand);
			}
		}
	}
}

// native thunk 0x14537b680, impl 0x14557f9f0
void UGrabbableComponent::SetAllowPaddling(bool bAllow)
{
	bAllowPaddling = bAllow;
	MARK_PROPERTY_DIRTY_FROM_NAME(UGrabbableComponent, bAllowPaddling, this);
}

// native thunk 0x14537b960, impl 0x145581d20
void UGrabbableComponent::SetGrabbingDisabled(bool bDisabled)
{
	if (bDisabled)
	{
		if (UGrabComponent* GrabComp = Grabber)
		{
			GrabComp->ReleaseGrabbed(true);
			if (AVRPlayerController* PC = GrabComp->Pawn->vrController)
			{
				PC->PlayHapticEffect(GrabComp->hapticForceRelease, GrabComp->isLeftHand ? EControllerHand::Left : EControllerHand::Right, 1.f, false);
				GrabComp->Pawn->GripBroken(GrabComp->isLeftHand);
			}
		}
	}
	bDisableGrabbing = bDisabled;
	MARK_PROPERTY_DIRTY_FROM_NAME(UGrabbableComponent, bDisableGrabbing, this);
}

// native thunk 0x14537bb70, impl 0x145585fe0
bool UGrabbableComponent::ShouldEndClimb(const FVector& Pos) const
{
	if (!ShouldEndClimbFunc)
	{
		return false;
	}
	return ShouldEndClimbFunc(Pos);
}

// 0x1455830e0
void UGrabbableComponent::SetLocalGrabbingDisabled(bool bDisabled)
{
	if (bDisabled)
	{
		if (Grabber != nullptr) // +0x278
		{
			Grabber->ForceRelease(true, true); // 0x1455b0c50
		}
		if (GrabberRef != nullptr) // +0x280
		{
			GrabberRef->ForceRelease(true); // 0x14552c920
		}
	}
	bDisableLocalGrabbing = bDisabled; // +0x651
}

// 0x145533490
bool UGrabbableComponent::IsGrabDisabled() const
{
	if (bDisableLocalGrabbing || bDisableGrabbing) // +0x651, +0x650
	{
		return true;
	}
	return GrabDisabledUntilTime > GetWorld()->TimeSeconds; // +0x654 vs World +0x6C0
}

// 0x14556a630
void UGrabbableComponent::BroadcastEndClimb(UGrabComponent* InGrabber)
{
	OnEndClimb.Broadcast(InGrabber); // +0x2B8
}

// 0x14557bc10
void UGrabbableComponent::ClearGrabber(UGrabComponent* InGrabber)
{
	if (InGrabber == Grabber) // +0x278
	{
		OnReleased.Broadcast(Grabber); // +0x2D8
		Grabber = nullptr;
		bIsGrabbed = false; // +0x272
	}
}

// 0x145586440 (UGrabbableComponent, name INFERRED): world transform the held prop should take for the hand. Free = Inverse(GrabToHand) * Hand;
// the constrained modes (0x14558ae40 / 0x14558c900 / 0x14555e520+0x145587eb0 / 0x14558a190 / 0x1455875f0) are not reconstructed yet and
// keep the primitive where it is (the switch's default result).
FTransform UGrabbableComponent::ComputeHeldTransform(AActor* HeldActor, UPrimitiveComponent* Primitive, const FTransform& HandTransform, const FTransform& GrabToHandTransform) const
{
	switch (ConstrainedMovement) // +0x338
	{
	case EGrabbableConstrainedMovement::Free:
		return GrabToHandTransform.Inverse() * HandTransform;
	default:
		// TODO(ida31419 stub): constrained grab solvers, see D-31419-STUBS
		return Primitive->GetComponentTransform(); // +0x1E0
	}
}
