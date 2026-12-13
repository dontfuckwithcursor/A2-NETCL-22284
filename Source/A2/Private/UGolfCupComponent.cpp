// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x1446dc440); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1447718a0): cited-game function CHANGED since CL 22284 (0x1446fa440); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145326240); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e9970): owned function CHANGED since CL 22284 (0x145398290); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d2cd0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453d3d80); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145432b10): cited-game function CHANGED since CL 22284 (0x1453dc340); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453dc430); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145448c30): cited-game function CHANGED since CL 22284 (0x1453f0410); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x1453f6180); re-reconstruct from the 31419 binary
// NOTE: Done: all 6 UFUNCTIONs (BallInCup 0x145432b10, OnGoalBeginOverlap 0x145448c30, SetCupVisibility 0x145450280,
// NOTE:   SetEnableArrowIndicator 0x1454502f0, SetEnableHUDIndicator 0x145450300, SetOutlineVisibility 0x145451d60).
// NOTE: BallInCup sends SendEvent<int32, ADiscEntity*> (0x1453d3d80[22284]); slot 197 0x1453f6180[22284] listens and fires OnBallInCup_Multicast,
// NOTE:   slot 200 0x1453e9970 drops the listeners.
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
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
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

// slot 198, 0x1453f6180[22284]
void UGolfCupComponent::LuauSlot198_BindServerData()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::LuauSlot198_BindServerData(); // 0x1447718a0
}

// slot 201, 0x1453e9970
void UGolfCupComponent::LuauSlot201_UnbindNetVars()
{
	if (UNetEventsManager* NetEventsManager = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr)
	{
		NetEventsManager->RemoveObjectListeners(this); // 0x1446dc440[22284]
	}
	Super::LuauSlot201_UnbindNetVars();
}

// 0x1453dc430[22284]: every machine fires the multicast delegate (+0x460)
void UGolfCupComponent::HandleBallInCupMulticast(int32 Score, ADiscEntity* Entity)
{
	OnBallInCup_Multicast.Broadcast(this, Score, Entity); // 0x145326240[22284]
}

// ctor 0x14542fa50 (shipping; ULuauBehavior() 0x144748860 first)
UGolfCupComponent::UGolfCupComponent()
{
	ComponentName = FString("golfCup"); // +0x360
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// native thunk 0x14537a0e0, impl 0x145432b10
void UGolfCupComponent::BallInCup(int32 Score, ADiscEntity* Entity)
{
	UWorld* World = GetWorld();
	if (World == nullptr || World->GetNetMode() != NM_Client)
	{
		UNetEventsManager* NetEventsManager = UWorld::GetSubsystem<UNetEventsManager>(GetWorld());
		const FString EventName = ObjectPrefabComponent->NetworkGUId + FString(TEXT("_GolfCupComponent_BallInCup"));
		if (NetEventsManager != nullptr)
		{
			NetEventsManager->SendEvent(EventName, Score, Entity); // SendEvent<int32, ADiscEntity*> 0x1453d3d80[22284]
		}
		OnBallInCup_Server.Broadcast(this, Score, Entity);
	}
}
// slot 198, 0x1453f6180[22284]
void UGolfCupComponent::LuauSlot198_BindServerData()
{
	Super::LuauSlot198_BindServerData(); // 0x1447718a0
	if (UNetEventsManager* NetEventsManager = GetWorld() != nullptr ? GetWorld()->GetSubsystem<UNetEventsManager>() : nullptr) // 0x146712e20[22284]
	{
		// AddListener<int32, ADiscEntity*> 0x1453d2cd0[22284] on "<prefab NetworkGUId (+0x438 -> +0x248)>_GolfCupComponent_BallInCup"
		NetEventsManager->AddListener<int32, ADiscEntity*>(this, &UGolfCupComponent::HandleBallInCupMulticast,
			ObjectPrefabComponent->NetworkGUId + FString(TEXT("_GolfCupComponent_BallInCup")));
	}
}
#endif // CL 22284 reference (stubbed)
