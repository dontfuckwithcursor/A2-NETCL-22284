// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145333610): cited-game function CHANGED since CL 22284 (0x1452f3f30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1452f4aa0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534a7f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453792f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453f5950); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454415e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14544fbc0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454501b0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454e4b40): owned function CHANGED since CL 22284 (0x145454120); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145456c30); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145459830); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454599b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145459e90); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454ed410): owned function CHANGED since CL 22284 (0x14545b3e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14545bd80); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14545ccb0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14545e3b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454619f0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145464630); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145465650); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145466880); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1454f82f0): owned function CHANGED since CL 22284 (0x145467150); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454689b0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145468a50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145475160); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145477a90); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547ad70); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547bff0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547f050); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547f4d0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14547f7a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145513ba0): owned function CHANGED since CL 22284 (0x1454863c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145489c20); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14548fc40); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145579f40): cited-game function CHANGED since CL 22284 (0x1454bd480); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1454e8da0); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor 0x1454e4b40 (incl. the 12 config pointers), GetLifetimeReplicatedProps, BeginPlay, EndPlay, OnRep_Stats (empty),
// NOTE:   Tick 0x145513ba0, FindSimulation 0x1454689b0[22284], CreateOrUpdateSimulation 0x14545ccb0[22284], RemoveSimulation 0x1454619f0[22284],
// NOTE:   OffsetSimulationTime 0x145459e90[22284], StepSimulation 0x145464630[22284], CompressQuat 0x145327f80.
// NOTE: Simulations is TMap<int32, FBallSimulation> at +0x300 (248-byte pairs, value at +8). Fixed step 0.011112 s (90 Hz); Tick
// NOTE:   caps the backlog at 0.05556 s by skipping whole frames.
// NOTE: finding: the ctor uses ConstructorHelpers::FObjectFinder for /Game/Config/C_PropHitHandSpeedRestitutionCurve and creates
// NOTE:   ReplayManager with NewObject in the transient package.
#include "ABallSimManager.h"
#include "A2ConfigSchema.h"
#include "AVRPawn.h"
#include "ADiscEntity.h"
#include "Net/UnrealNetwork.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/Package.h"
#include "Curves/CurveFloat.h"
#include "Components/PrimitiveComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/GameInstance.h"
#include "TimerManager.h"
#include "UA2BallEntity.h"
#include "UA2Config.h" // CL 31419: non-reflected shim over the UAAConfig accessors (deviation D-31419-CONFIG)
#include "UA2PhysicsSync.h"
#include "UBallSimReplayManager.h"
#include "UOfflineBallSimSubsystem.h"
#include "UPropMovementComponent.h"

UCurveFloat* ABallSimManager::GPropHitHandSpeedRestitutionCurve = nullptr;

namespace BallSim
{
	static constexpr double FixedStep = 0.011112;      // 1 / 90 s
	static constexpr double MaxBacklog = 0.05556;      // 5 steps
	static constexpr double FramesPerSecond = 89.99280057595392; // 1 / FixedStep
}

ABallSimManager::ABallSimManager()
{
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): uint8* Config = UA2Config::GetConfigValues(this); // 0x1452ffb20, re-read per pointer in shipping
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackClientVerification = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::rollbackClientVerification);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackClientRecord = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::rollbackClientRecord);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgDoRollbackCombineVel = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::doRollbackCombineVel);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgDoRollbackAlwaysPushback = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::doRollbackAlwaysPushback);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackAlwaysPushbackPct = A2ConfigValuePtr<const float>(Config, A2ConfigKeys::rollbackAlwaysPushbackPct);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgEnableBallControlHandling = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::enableBallControlHandling);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgEnableBallPaddleHandling = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::enableBallPaddleHandling);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgDoRollbackPlayerPushback = A2ConfigValuePtr<const bool>(Config, A2ConfigKeys::doRollbackPlayerPushback);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackPlayerPushbackPct = A2ConfigValuePtr<const float>(Config, A2ConfigKeys::rollbackPlayerPushbackPct);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackPushbackBallSlowdown = A2ConfigValuePtr<const float>(Config, A2ConfigKeys::rollbackPushbackBallSlowdown);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackPushbackClamp = A2ConfigValuePtr<const float>(Config, A2ConfigKeys::rollbackPushbackClamp);
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): CfgRollbackPushbackDisableContactTime = A2ConfigValuePtr<const float>(Config, A2ConfigKeys::rollbackPushbackDisableContactTime);

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
	bReplicates = true;
	bAlwaysRelevant = true;
	PrimaryActorTick.bCanEverTick = true;

	static ConstructorHelpers::FObjectFinder<UCurveFloat> RestitutionCurve(TEXT("UCurveFloat '/Game/Config/C_PropHitHandSpeedRestitutionCurve'"));
	if (RestitutionCurve.Succeeded())
	{
		PropHitHandSpeedRestitutionCurve = RestitutionCurve.Object;
	}

	ReplayManager = NewObject<UBallSimReplayManager>(GetTransientPackage(), UBallSimReplayManager::StaticClass());
}

// vtable slot 62, shipping 0x1454f82f0
void ABallSimManager::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ABallSimManager, SimulationsOutline);
	DOREPLIFETIME(ABallSimManager, Stats);
}

// vtable slot 114, shipping 0x1454ed410
void ABallSimManager::BeginPlay()
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::BeginPlay();
}

void ABallSimManager::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

// shipping 0x1454689b0[22284]
FBallSimulation* ABallSimManager::FindSimulation(int32 SimIndex)
{
	return Simulations.Find(SimIndex);
}

// shipping 0x145327f80 (quantizer 0x145579f40: (v - min) / (max - min) * 1024, clamped to 1023)
uint32 ABallSimManager::CompressQuat(const FQuat& Quat)
{
	const auto Quantize = [](double Value) -> uint32
	{
		const float Range = 0.707f; // dword 0x1496df120
		const uint32 Result = (uint32)(uint16)(int32)((((float)Value + Range) / (Range + Range)) * 1024.0f);
		return (Result & 0xFFFF) >= 0x400 ? 1023u : Result;
	};
	const double Components[4] = { Quat.X, Quat.Y, Quat.Z, Quat.W };
	uint32 Pos[4];
	uint32 Neg[4];
	for (int32 Index = 0; Index < 4; ++Index)
	{
		Pos[Index] = Quantize(Components[Index]);
		Neg[Index] = Quantize(-Components[Index]);
	}
	// Largest of |x|, |y|, |z| (earlier wins ties), then w if strictly larger. The largest is dropped and the other three are packed
	// with the sign flipped when the largest is negative.
	int32 Largest = 0;
	double LargestAbs = FMath::Abs(Components[0]);
	if (FMath::Abs(Components[1]) > LargestAbs)
	{
		Largest = 1;
		LargestAbs = FMath::Abs(Components[1]);
	}
	if (FMath::Abs(Components[2]) > LargestAbs)
	{
		Largest = 2;
		LargestAbs = FMath::Abs(Components[2]);
	}
	if (FMath::Abs(Components[3]) > LargestAbs)
	{
		Largest = 3;
	}
	const uint32* Source = Components[Largest] < 0.0 ? Neg : Pos;
	uint32 Packed = (uint32)Largest;
	for (int32 Index = 0; Index < 4; ++Index)
	{
		if (Index != Largest)
		{
			Packed = (Packed << 10) | Source[Index];
		}
	}
	return Packed;
}

// shipping 0x14545ccb0[22284]
void ABallSimManager::CreateOrUpdateSimulation(int32 SimIndex, int32 Version, const TArray<uint8>& InPlayerIndexes, ATicketManager* TicketMan, UPrimitiveComponent* Ball, uint8 LocalPlayerIndex)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// shipping 0x1454619f0[22284]
void ABallSimManager::RemoveSimulation(int32 SimIndex)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
}

// shipping 0x145459e90[22284]
void ABallSimManager::OffsetSimulationTime(int32 SimIndex, double OffsetDelta)
{
	FBallSimulation* Sim = Simulations.Find(SimIndex); // shipping writes through null + 8 when missing
	if (Sim == nullptr)
	{
		return;
	}
	Sim->TimeAccumulator += OffsetDelta;
	if (FMath::Abs(OffsetDelta) > 0.5)
	{
		const double Total = (double)Sim->Frame * BallSim::FixedStep + Sim->TimeAccumulator;
		Sim->Frame = (int32)(Total * BallSim::FramesPerSecond + Total * BallSim::FramesPerSecond - 0.5) >> 1; // round to nearest
		Sim->TimeAccumulator = Total - (double)Sim->Frame * BallSim::FixedStep;
	}
}

bool GBallSimRecording = false;

// shipping 0x1455019f0: rounds each component to a multiple of 1 / 2^Bits (half away from zero).
void ABallSimManager::QuantizeBallSimVectorBits(FVector& Vector, int32 Bits)
{
	const double Scale = (double)(int32)(1LL << Bits);
	for (int32 Axis = 0; Axis < 3; ++Axis)
	{
		const double Scaled = Scale * Vector[Axis];
		const double Bias = Scaled > 0.0 ? 0.5 : (Scaled < 0.0 ? -0.5 : 0.0);
		Vector[Axis] = (double)(int32)(Scaled + Bias) * (1.0 / Scale);
	}
}

// shipping 0x1454599b0[22284]
bool ABallSimManager::AddPlayerInput(int32 SimIndex, uint8 PlayerIndex, FBallSimPlayerInputs Input, bool bOverwrite, bool& bOutAlreadyHadInput)
{
	bOutAlreadyHadInput = false;
	FBallSimulation* Sim = Simulations.Find(SimIndex);
	if (Sim == nullptr)
	{
		return false;
	}
	if (FMath::Abs(Sim->Frame - Input.CommandFrame) > 100)
	{
		return false;
	}
	// Inputs are rounded the same way on every machine so the simulations agree.
	QuantizeBallSimVectorBits(Input.Head.Position, 3);
	QuantizeBallSimVectorBits(Input.Head.Velocity, 0);
	QuantizeBallSimVectorBits(Input.Head.InstantVelocity, 0);
	QuantizeBallSimVectorBits(Input.LeftHand.Position, 3);
	QuantizeBallSimVectorBits(Input.LeftHand.Velocity, 0);
	QuantizeBallSimVectorBits(Input.LeftHand.InstantVelocity, 0);
	QuantizeBallSimVectorBits(Input.RightHand.Position, 3);
	QuantizeBallSimVectorBits(Input.RightHand.Velocity, 0);
	QuantizeBallSimVectorBits(Input.RightHand.InstantVelocity, 0);
	QuantizeBallSimVectorBits(Input.HMDVelocity, 0);
	QuantizeBallSimVectorBits(Input.BaseVelocity, 0);
	QuantizeBallSimVectorBits(Input.BodyPos, 0);

	TArray<FBallSimPlayerInputs>& Inputs = Sim->PlayerInputs.FindOrAdd(PlayerIndex); // 0x14544fbc0[22284]
	for (int32 Index = 0; Index < Inputs.Num(); ++Index)
	{
		if (Inputs[Index].CommandFrame == Input.CommandFrame)
		{
			if (!Inputs[Index].bMissedInput)
			{
				bOutAlreadyHadInput = true;
			}
			if (bOverwrite)
			{
				Inputs[Index] = Input;
				return true;
			}
			return false;
		}
		if (Inputs[Index].CommandFrame > Input.CommandFrame)
		{
			Inputs.Insert(Input, Index); // kept sorted by CommandFrame
			return true;
		}
	}
	Inputs.Add(Input);
	return true;
}

// shipping 0x145477a90[22284]
void ABallSimManager::SetPendingServerState(int32 SimIndex, const FBallSimState& State)
{
	if (FBallSimulation* Sim = Simulations.Find(SimIndex))
	{
		if (Sim->PendingServerState.CommandFrame <= State.CommandFrame)
		{
			Sim->PendingServerState = State; // 0x1452f4aa0[22284]
		}
	}
}

// shipping 0x145465650[22284] (-1 when the sim does not exist)
int32 ABallSimManager::GetSimulationFrame(int32 SimIndex) const
{
	const FBallSimulation* Sim = Simulations.Find(SimIndex);
	return Sim != nullptr ? Sim->Frame : -1;
}

// shipping 0x145464630[22284]
void ABallSimManager::StepSimulation(int32 SimIndex, bool bLastSubStep)
{
	FBallSimulation* Sim = Simulations.Find(SimIndex);
	if (Sim == nullptr)
	{
		return;
	}
	for (int32 PlayerIndex = 0; PlayerIndex < Sim->Players.Num(); ++PlayerIndex)
	{
		AVRPawn* Pawn = Sim->Players[PlayerIndex].Pawn.Get();
		if (Pawn != nullptr && Pawn->IsLocallyControlled()) // vtable +0x7D8
		{
			Pawn->GenerateBallSimInput(SimIndex, Sim->Frame + 1, bLastSubStep && !Sim->bUnknown08); // 0x1454e8da0[22284]
		}
	}
	const double StepTime = Sim->bFixedTimeStep ? BallSim::FixedStep : Sim->TimeAccumulator;
	SimulateFrame(SimIndex, *Sim, StepTime, false, false); // 0x14547f7a0[22284] (xmm3 = the step time)
	Sim->TimeAccumulator -= StepTime;
}

// shipping 0x145513ba0
void ABallSimManager::Tick(float DeltaSeconds)
{
	// TODO(ida31419 stub): the CL 22284 body no longer compiles against the CL 31419 layout (kept in the
	// CL 22284 reference block at the end of this file); reconstruct it from the 31419 binary. CODE_DEVIATIONS D-31419-STUBS.
	Super::Tick(DeltaSeconds);
}

// native thunk 0x14531db40 (body is empty in shipping)
// 0x1454f37e0
void ABallSimManager::DisablePlayerBallCollision(uint8 PlayerIndex, float Duration, float TimeThreshold)
{
	// TODO(ida31419 stub): walks the simulations (+0x448) and switches the player's ball collision off for Duration; body not
	// reconstructed yet. CODE_DEVIATIONS D-31419-STUBS.
}

void ABallSimManager::OnRep_Stats()
{
}


#if 0 // CL 22284 reference (stubbed): these bodies did not compile against the CL 31419 layout
// shipping 0x14545ccb0[22284]
void ABallSimManager::CreateOrUpdateSimulation(int32 SimIndex, int32 Version, const TArray<uint8>& InPlayerIndexes, ATicketManager* TicketMan, UPrimitiveComponent* Ball, uint8 LocalPlayerIndex)
{
	UE_LOG(LogTemp, Verbose, TEXT("BallSim: create/update sim %d (server %d)"), SimIndex, GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_ListenServer);

	FBallSimulation Sim;
	if (const FBallSimulation* Existing = Simulations.Find(SimIndex))
	{
		Sim = *Existing; // 0x145456c30[22284]
	}
	Sim.Version = Version;

	// Players no longer listed are removed (back to front).
	for (int32 PlayerIndex = Sim.Players.Num() - 1; PlayerIndex >= 0; --PlayerIndex)
	{
		if (!InPlayerIndexes.Contains(Sim.Players[PlayerIndex].PlayerIndex))
		{
			Sim.Players.RemoveAt(PlayerIndex);
		}
	}

	// New players get four contacts: head, left hand, right hand, body.
	for (const uint8 NewIndex : InPlayerIndexes)
	{
		if (NewIndex == 0) // shipping skips index 0
		{
			continue;
		}
		if (Sim.Players.ContainsByPredicate([NewIndex](const FBallSimPlayer& Player) { return Player.PlayerIndex == NewIndex; }))
		{
			continue;
		}
		FBallSimPlayer Player;
		Player.PlayerIndex = NewIndex;
		Player.Pawn = AVRPawn::GetPlayerByID(GetWorld(), NewIndex);
		if (!Player.Pawn.IsValid())
		{
			UE_LOG(LogTemp, Warning, TEXT("BallSim: no pawn for player %d"), NewIndex);
		}

		FBallSimContactState Contact; // 0x145333610
		Contact.Index = -1;
		Contact.Rotation.CompressedValue = CompressQuat(FQuat::Identity);
		Contact.Colliding = false;
		Contact.bPushingPlayerBack = false;
		Contact.ContactDisabledTimer = 0.f;

		FBallSimOfflineContactState Offline;
		Offline.PlayerIndex = NewIndex;
		Offline.IsLocalPlayer = LocalPlayerIndex == NewIndex;
		Offline.RestingContactHapticMaxSize = 7;
		Offline.RestingContactHapticHistory.Init(0.f, 7);

		struct FContactSetup { EBallSimContactType Type; EControllerHand Hand; };
		static const FContactSetup Setups[4] = {
			{ HEAD, EControllerHand::HMD },
			{ HAND, EControllerHand::Left },
			{ HAND, EControllerHand::Right },
			{ BODY, EControllerHand::Special }, // 17
		};
		for (int32 ContactIndex = 0; ContactIndex < 4; ++ContactIndex)
		{
			Contact.Index = (int8)ContactIndex;
			Player.Contacts.Add(Contact);
			Offline.ContactType = Setups[ContactIndex].Type;
			Offline.Hand = Setups[ContactIndex].Hand;
			Player.OfflineContacts.Add(Offline);
		}
		Sim.Players.Add(Player);
	}

	Sim.PlayerIndexes = InPlayerIndexes;
	if (TicketMan != nullptr)
	{
		Sim.TicketMan = TicketMan;
	}
	if (Ball != nullptr)
	{
		Sim.Balls.Reset();
		Sim.Balls.Add(Ball);
		for (UPrimitiveComponent* SimBall : Sim.Balls)
		{
			AActor* BallOwner = SimBall->GetOwner();
			UA2PhysicsSync* Sync = BallOwner->FindComponentByClass<UA2PhysicsSync>();
			UPropMovementComponent* Movement = BallOwner->FindComponentByClass<UPropMovementComponent>();
			UA2BallEntity* Entity = BallOwner->FindComponentByClass<UA2BallEntity>();
			Entity->SetInBallSim(true);   // 0x1453792f0[22284]
			Movement->SetInBallSim(true); // 0x1453f5950[22284]
			Sync->SetInBallSim(true);     // 0x1454415e0[22284]
		}
	}

	Simulations.Add(SimIndex, MoveTemp(Sim)); // 0x1454501b0[22284] / copy-assign 0x145456c30[22284] when present
}
// shipping 0x1454619f0[22284]
void ABallSimManager::RemoveSimulation(int32 SimIndex)
{
	UE_LOG(LogTemp, Verbose, TEXT("BallSim: remove sim %d (server %d)"), SimIndex, GetWorld() != nullptr && GetWorld()->GetNetMode() == NM_ListenServer);
	FBallSimulation* Sim = Simulations.Find(SimIndex); // shipping dereferences a missing sim as null + 0x50
	if (Sim != nullptr)
	{
		for (UPrimitiveComponent* SimBall : Sim->Balls)
		{
			if (IsValid(SimBall))
			{
				AActor* BallOwner = SimBall->GetOwner();
				UA2PhysicsSync* Sync = BallOwner->FindComponentByClass<UA2PhysicsSync>();
				UPropMovementComponent* Movement = BallOwner->FindComponentByClass<UPropMovementComponent>();
				UA2BallEntity* Entity = BallOwner->FindComponentByClass<UA2BallEntity>();
				Entity->SetInBallSim(false);
				Sync->SetInBallSim(false);
				Movement->SetInBallSim(false);
			}
		}
	}
	Simulations.Remove(SimIndex); // 0x14547bff0[22284]
}
// shipping 0x145513ba0
void ABallSimManager::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	UWorld* World = GetWorld();
	const bool bClient = World != nullptr && World->GetNetMode() == NM_Client;
	if (!bOwnerAssigned && bClient && AVRPawn::GetLocalInstanceWithWorld(World) != nullptr)
	{
		SetOwner(AVRPawn::GetLocalInstanceWithWorld(World)); // vtable +0x370
		bOwnerAssigned = true;
	}

	// Clients follow the replicated outlines: join the sims the local player is listed in, leave the others.
	if (bClient && AVRPawn::GetLocalInstanceWithWorld(World) != nullptr)
	{
		for (int32 OutlineIndex = 0; OutlineIndex < SimulationsOutline.Num(); ++OutlineIndex)
		{
			const FBallSimulationOutline& Outline = SimulationsOutline[OutlineIndex];
			const uint8 LocalIndex = AVRPawn::GetLocalInstanceWithWorld(World)->PlayerIndex;
			if (Outline.PlayerIndexes.Contains(LocalIndex))
			{
				const FBallSimulation* Existing = Simulations.Find(Outline.SimIndex);
				if (Existing != nullptr && Existing->Version >= Outline.Version)
				{
					continue;
				}
				if (Outline.Balls.Num() <= 0)
				{
					continue;
				}
				UPrimitiveComponent* Ball = Outline.Balls[0]->FindComponentByClass<UPrimitiveComponent>();
				CreateOrUpdateSimulation(Outline.SimIndex, Outline.Version, Outline.PlayerIndexes, Outline.TicketMan, Ball, AVRPawn::GetLocalInstanceWithWorld(World)->PlayerIndex);
				LocalSimIndex = Outline.SimIndex;
			}
			else
			{
				if (Simulations.Find(Outline.SimIndex) == nullptr)
				{
					continue;
				}
				RemoveSimulation(Outline.SimIndex);
				if (LocalSimIndex == Outline.SimIndex)
				{
					LocalSimIndex = -1;
				}
			}
			if (OfflineBallSimSubsystem != nullptr)
			{
				OfflineBallSimSubsystem->RefreshOfflineSimulation(); // 0x14547ad70[22284]
			}
		}
	}

	for (TPair<int32, FBallSimulation>& Pair : Simulations)
	{
		const int32 SimIndex = Pair.Key;
		if (SimIndex == 999)
		{
			continue;
		}
		FBallSimulation& Sim = Pair.Value;
		if (Sim.PendingServerState.CommandFrame >= 0)
		{
			ApplyServerState(SimIndex, Sim.PendingServerState); // 0x14548fc40[22284]
			Sim.PendingServerState.CommandFrame = -1;
		}
		Sim.TimeAccumulator += DeltaSeconds;
		if (Sim.TimeAccumulator > BallSim::MaxBacklog)
		{
			do
			{
				Sim.TimeAccumulator -= BallSim::FixedStep;
				++Sim.Frame;
			}
			while (Sim.TimeAccumulator > BallSim::MaxBacklog);
		}
		if (bClient && Sim.TimeAccumulator > 0.0)
		{
			StepSimulation(SimIndex, Sim.TimeAccumulator < BallSim::FixedStep * 2.0);
		}
		while (Sim.TimeAccumulator >= BallSim::FixedStep)
		{
			StepSimulation(SimIndex, Sim.TimeAccumulator < BallSim::FixedStep * 2.0);
		}
	}

	PostSimulationTick(DeltaSeconds); // 0x145489c20[22284]

	if (!bSendSimResults)
	{
		return;
	}
	for (TPair<int32, FBallSimulation>& Pair : Simulations)
	{
		FBallSimulation& Sim = Pair.Value;
		FBallSimState LastState;
		if (Sim.States.Num() > 0)
		{
			LastState = Sim.States.Last();
			// Only colliding (or still disabled) contacts are sent.
			for (int32 PlayerStateIndex = LastState.PlayerStates.Num() - 1; PlayerStateIndex >= 0; --PlayerStateIndex)
			{
				TArray<FBallSimContactState>& Contacts = LastState.PlayerStates[PlayerStateIndex].ContactStates;
				for (int32 ContactIndex = Contacts.Num() - 1; ContactIndex >= 0; --ContactIndex)
				{
					if (!Contacts[ContactIndex].Colliding && Contacts[ContactIndex].ContactDisabledTimer <= 0.f)
					{
						Contacts.RemoveAt(ContactIndex);
					}
				}
				if (Contacts.Num() == 0)
				{
					LastState.PlayerStates.RemoveAt(PlayerStateIndex);
				}
			}
		}

		TArray<uint8> ResultPlayers;
		TArray<FBallSimPlayerInputs> ResultInputs;
		for (const FBallSimPlayer& Player : Sim.Players)
		{
			const AVRPawn* Pawn = Player.Pawn.Get();
			if (Pawn == nullptr)
			{
				continue;
			}
			const TArray<FBallSimPlayerInputs>* Inputs = Sim.PlayerInputs.Find(Pawn->PlayerIndex);
			if (Inputs != nullptr && Inputs->Num() > 0)
			{
				ResultPlayers.Add(Pawn->PlayerIndex);
				ResultInputs.Add(Inputs->Last());
			}
		}
		for (const FBallSimPlayer& Player : Sim.Players)
		{
			AVRPawn* Pawn = Player.Pawn.Get();
			if (Pawn == nullptr)
			{
				continue;
			}
			int8 MissedInputs = 0;
			int8 MissedInputsCaughtInBuffer = 0;
			if (const TArray<FBallSimPlayerInputs>* Inputs = Sim.PlayerInputs.Find(Pawn->PlayerIndex))
			{
				for (const FBallSimPlayerInputs& Input : *Inputs)
				{
					if (Input.CommandFrame < Sim.Frame)
					{
						if (Input.bMissedInput)
						{
							++MissedInputs;
						}
						if (Input.bMissedInputCaughtInBuffer)
						{
							++MissedInputsCaughtInBuffer;
						}
					}
				}
			}
			Pawn->Client_SendServerSimResults(LastState, ResultPlayers, ResultInputs, MissedInputs, MissedInputsCaughtInBuffer); // 0x14534a7f0[22284]
		}
	}
}

// vtable slot 114, shipping 0x1454ed410
void ABallSimManager::BeginPlay()
{
	Super::BeginPlay();

	if (GPropHitHandSpeedRestitutionCurve == nullptr)
	{
		GPropHitHandSpeedRestitutionCurve = PropHitHandSpeedRestitutionCurve;
	}

	UWorld* World = GetWorld();
	if (World && World->GetNetMode() == NM_ListenServer)
	{
		FTimerHandle TimerHandle;
		GetWorldTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateUObject(this, &ABallSimManager::OnListenServerTimer), 1.5f, true, -1.0f); // flt 0x1473c6ef0[22284] / 0x1473b0034[22284]
	}

	OfflineBallSimSubsystem = GetGameInstance()->GetSubsystem<UOfflineBallSimSubsystem>();
	if (OfflineBallSimSubsystem)
	{
		OfflineBallSimSubsystem->BallSimManager = this;
		OfflineBallSimSubsystem->RefreshOfflineSimulation(); // 0x14547ad70[22284]
	}
}
#endif // CL 22284 reference (stubbed)