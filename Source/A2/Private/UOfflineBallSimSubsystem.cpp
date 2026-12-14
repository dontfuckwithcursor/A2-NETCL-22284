// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145382ee0): owned function CHANGED since CL 22284 (0x14532f380); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14545ccb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454689b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547ad70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547b6e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547b700); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: The ctor (inlined into the ictor 0x145382ee0) only sets OfflineSimIndex (+0x30) to -2 (member initializer in the header).
// NOTE: RefreshOfflineSimulation 0x14547ad70[22284] is called by ABallSimManager (BeginPlay / Tick), AVRPawn::BeginPlay (after setting
// NOTE:   LocalPlayer, 0x14547b6e0[22284]) and UPropMovementComponent (after editing Props, 0x14547b700[22284]).
#include "UOfflineBallSimSubsystem.h"
#include "ABallSimManager.h"
#include "ADiscEntity.h"
#include "AA2RollbackManager.h"
#include "AVRPawn.h"
#include "UPropMovementComponent.h"

// shipping 0x145545fc0 (CL 31419; 0x14547ad70[22284])
void UOfflineBallSimSubsystem::RefreshOfflineSimulation()
{
	if (!BallSimManager.IsValid() || !RollbackManager.IsValid())
	{
		return;
	}
	TArray<uint8> PlayerIndexes;
	uint8 LocalPlayerIndex = 0xFF;
	if (LocalPlayer.IsValid())
	{
		PlayerIndexes.Add(LocalPlayer.Get()->PlayerIndex); // +0x16FB
		LocalPlayerIndex = LocalPlayer.Get()->PlayerIndex;
	}
	BallSimManager.Get()->CreateOrUpdateSimulation(-2, 0, PlayerIndexes, nullptr, nullptr, LocalPlayerIndex); // 0x1454ee790
	FBallSimulation* Sim = BallSimManager.Get()->Simulations.Find(-2); // shipping writes through null + 4 when missing
	Sim->bUnknown08 = true;
	Sim->bFixedTimeStep = true;
	Sim->Discs.Reset();
	for (const TWeakObjectPtr<UPropMovementComponent>& PropPtr : Props)
	{
		if (!PropPtr.IsValid() || PropPtr.Get()->IsInBallSim()) // +0x4D8
		{
			continue;
		}
		ADiscEntity* Disc = Cast<ADiscEntity>(PropPtr.Get()->GetOwner());
		if (IsValid(Disc))
		{
			Sim->Discs.Add(Disc);
		}
	}
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// shipping 0x14547ad70[22284]
void UOfflineBallSimSubsystem::RefreshOfflineSimulation()
{
	ABallSimManager* Manager = BallSimManager.Get();
	if (Manager == nullptr)
	{
		return;
	}
	TArray<uint8> PlayerIndexes;
	uint8 LocalPlayerIndex = 0xFF;
	if (AVRPawn* Pawn = LocalPlayer.Get())
	{
		PlayerIndexes.Add(Pawn->PlayerIndex); // +0x1C22
		LocalPlayerIndex = Pawn->PlayerIndex;
	}
	Manager->CreateOrUpdateSimulation(OfflineSimIndex, 0, PlayerIndexes, nullptr, nullptr, LocalPlayerIndex); // 0x14545ccb0[22284]
	FBallSimulation* Sim = Manager->FindSimulation(OfflineSimIndex); // 0x1454689b0[22284]
	Sim->bUnknown08 = true;
	Sim->bFixedTimeStep = true;
	Sim->Balls.Reset();
	for (const TWeakObjectPtr<UPropMovementComponent>& PropPtr : Props)
	{
		UPropMovementComponent* Prop = PropPtr.Get();
		if (Prop != nullptr && !Prop->IsInBallSim()) // +0x4D0, the "in ball sim" flag
		{
			Sim->Balls.Add(Prop->UpdatedPrimitive); // +0xB0
		}
	}
}
#endif // CL 22284 reference (stubbed)
// CL 31419 0x1455466e0
void UOfflineBallSimSubsystem::AddProp(UPropMovementComponent* Prop)
{
	Props.Add(Prop); // +0x60
	bPropsDirty = true; // +0x40
}
// CL 31419 0x145555100
void UOfflineBallSimSubsystem::RemoveProp(UPropMovementComponent* Prop)
{
	Props.Remove(Prop);
	bPropsDirty = true;
}

// CL 31419 0x1455466c0
void UOfflineBallSimSubsystem::SetLocalPlayer(AVRPawn* Pawn)
{
	LocalPlayer = Pawn;
	bPropsDirty = true;
}

// CL 31419 0x145546740
void UOfflineBallSimSubsystem::SetRollbackManager(AA2RollbackManager* Manager)
{
	RollbackManager = Manager;
	bPropsDirty = true;
}

// CL 31419 0x1455466a0
void UOfflineBallSimSubsystem::SetBallSimManager(ABallSimManager* Manager)
{
	BallSimManager = Manager; // +0x4C
	bPropsDirty = true;       // +0x40
}

// CL 31419 0x1455550b0
void UOfflineBallSimSubsystem::ClearLocalPlayer(AVRPawn* Pawn)
{
	if (LocalPlayer == Pawn) // 0x141e259d0
	{
		LocalPlayer = nullptr;
		bPropsDirty = true;
	}
}

TStatId UOfflineBallSimSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UOfflineBallSimSubsystem, STATGROUP_Tickables);
}

// 0x145552b90
void UOfflineBallSimSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (bPropsDirty) // +0x40
	{
		bPropsDirty = false;
		RefreshOfflineSimulation(); // 0x145545fc0
	}
}
