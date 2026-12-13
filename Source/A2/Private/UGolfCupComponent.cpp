// @reconstructed (CL 31419)
// NOTE: Done: all 6 UFUNCTIONs (BallInCup 0x145432b10, OnGoalBeginOverlap 0x145448c30, SetCupVisibility 0x145450280,
// NOTE:   SetEnableArrowIndicator 0x1454502f0, SetEnableHUDIndicator 0x145450300, SetOutlineVisibility 0x145451d60).
// NOTE: CL 31419: BallInCup broadcasts OnBallInCup_Multicast directly (no net event); slot 198 0x145452f90 no longer listens;
// NOTE:   slot 201 0x1453efb60 still drops the object's listeners.
// NOTE: Findings: 0x145424ab0/0x145424c70/0x145424e30/0x145424ff0 = the sparse-delegate Broadcast bodies;
// NOTE:   0x145326240[22284] = FGolfCupDelegate broadcast; 0x140fd30a0 = FString operator+.
#include "UGolfCupComponent.h"
#include "ADiscEntity.h"
#include "UPrefabComponent.h"
#include "UNetEventsManager.h"
#include "Engine/World.h"

// native thunk 0x14537a0e0, impl 0x145432b10
void UGolfCupComponent::BallInCup(int32 Score, ADiscEntity* Entity)
{
	// CL 31419: no "_GolfCupComponent_BallInCup" net event any more; the multicast delegate fires directly.
	OnBallInCup_Multicast.Broadcast(this, Score, Entity); // +0x460, 0x145379ca0
}

// native thunk 0x14537a770, impl 0x145448c30: shipping only evaluates Cast<ADiscEntity>(OtherActor) and discards it.
void UGolfCupComponent::OnGoalBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor)
	{
		Cast<ADiscEntity>(OtherActor);
	}
}

// native thunk 0x14537b710, impl 0x145450280
void UGolfCupComponent::SetCupVisibility(bool Show)
{
	OnSetCupVisibility.Broadcast(Show);
}

// native thunk 0x14537b840, impl 0x1454502f0
void UGolfCupComponent::SetEnableArrowIndicator(bool Enable)
{
	OnSetEnableArrowIndicator.Broadcast(Enable);
}

// native thunk 0x14537b8d0, impl 0x145450300
void UGolfCupComponent::SetEnableHUDIndicator(bool Enable)
{
	OnSetEnableHUDIndicator.Broadcast(Enable);
}

// native thunk 0x14537b9f0, impl 0x145451d60
void UGolfCupComponent::SetOutlineVisibility(bool Show)
{
	OnSetOutlineVisibility.Broadcast(Show);
}

// slot 198, 0x145452f90
void UGolfCupComponent::LuauSlot198_BindServerData()
{
	Super::LuauSlot198_BindServerData(); // 0x14477d6c0
	// CL 31419 dropped the BallInCup listener; the subsystem lookup (0x14473bc00, tail call) is all that is left.
	(void)GetWorld()->GetSubsystem<UNetEventsManager>();
}

// slot 201, 0x1453efb60
void UGolfCupComponent::LuauSlot201_UnbindNetVars()
{
	GetWorld()->GetSubsystem<UNetEventsManager>()->RemoveObjectListeners(this); // 0x14473bc00, 0x1446f85d0
	Super::LuauSlot201_UnbindNetVars(); // 0x1447534f0 (tail call)
}

// ctor 0x14542fa50 (shipping; ULuauBehavior() 0x144748860 first)
UGolfCupComponent::UGolfCupComponent()
{
	ComponentName = FString("golfCup"); // +0x368
}
