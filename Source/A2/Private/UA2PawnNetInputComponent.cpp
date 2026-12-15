#include "UA2PawnNetInputComponent.h"
#include "AA2RollbackManager.h"
#include "ABallSimManager.h"
#include "APlayerRenderer.h"
#include "AVRPawn.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "UA2AnimationSubsystem.h"

// ctor 0x1454e5fa0 (member defaults are the header initialisers)
UA2PawnNetInputComponent::UA2PawnNetInputComponent()
{
	PrimaryComponentTick.bCanEverTick = false; // +0x42 &= 0xFD
	SetIsReplicatedByDefault(true);           // 0x1437183b0
}

namespace A2BallSim
{
	FBallSimPlayerInputs DefaultInput(); // ABallSimManagerSimulate.cpp (0x145326be0 ctor + identity rotations)
	void ExtrapolateInput(FBallSimPlayerInputs& Input, int32 FramesAhead, const FBallSimPlayerInputs& Previous, int32 Gap); // 0x1454f4f50
	void QuantizeInput(FBallSimPlayerInputs& Input, bool bServer); // 0x14550ebd0

	// round(Seconds * 90) frames, as shipping computes it ((int)(2x + 0.5) >> 1)
	static int32 HistoryFrames(double Seconds)
	{
		return (int32)(Seconds * 89.99280057595392 + Seconds * 89.99280057595392 + 0.5) >> 1;
	}
}

void UA2PawnNetInputComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(UA2PawnNetInputComponent, LatestInput);
}

// native thunk 0x145329290
void UA2PawnNetInputComponent::Client_NewSendOtherPlayerInputs_Implementation(uint8 PlayerIndex, const FFastRollbackPlayerInputs& FastInputs)
{
	// impl 0x1454f11c0: another player's rollback input, relayed by the server in its compact form.
	if (!EnsureManagers())
	{
		return;
	}
	AVRPawn* Other = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex); // 0x1455b26f0
	if (!IsValid(Other))
	{
		return;
	}
	FRollbackPlayerInputs Inputs; // 0x145390ee0
	Inputs.CommandFrame = FastInputs.CommandFrame;
	Inputs.FinalPosition = FastInputs.FinalPosition;
	Inputs.FinalRotation = FastInputs.FinalRotation.ToQuat(); // 0x145370bd0
	Inputs.FinalVelocity = FastInputs.FinalVelocity;
	Inputs.LeftHand.Position = FastInputs.LeftHandPosition;
	Inputs.LeftHand.Rotation = FastInputs.LeftHandRotation;
	Inputs.RightHand.Position = FastInputs.RightHandPosition;
	Inputs.RightHand.Rotation = FastInputs.RightHandRotation;
	Inputs.BodyPos = FastInputs.BodyPos;
	Inputs.BodyRot = FastInputs.BodyRot;
	bool bReplacedReal = false;
	Other->NetInputComponent->AddNewInput(Inputs, false, bReplacedReal); // +0x1668
}

// native thunk 0x1453293a0
void UA2PawnNetInputComponent::Client_ReportMissedInputs_Implementation(uint32 CommandFrame, uint32 ServerFrame, uint64 MissedInputs, uint64 MissedInputsInBuffer)
{
	// impl 0x1454f1340
	if (bManagersFound)
	{
		MissedInputsReportFrame = BallSimManager->Frame; // +0x2F0
		MissedInputsReported = (uint8)FMath::CountBits(MissedInputs);
		MissedInputsInBufferReported = (uint8)FMath::CountBits(MissedInputsInBuffer);
	}
}

// native thunk 0x1453294f0
void UA2PawnNetInputComponent::Client_ReportRollbackAvgWorstRemainingTime_Implementation(double AvgWorstRemainingTime)
{
	// impl 0x1454f1410: shift both simulation clocks when the server saw our inputs arrive too early or too late.
	if (!bManagersFound || (AvgWorstRemainingTime >= 0.016668 && AvgWorstRemainingTime <= 0.033336))
	{
		return;
	}
	const float Diff = (float)(AvgWorstRemainingTime - TargetRemainingTime); // +0xC0
	double Offset;
	if (FMath::Abs(Diff) > 0.05f)
	{
		UE_LOG(LogTemp, Display, TEXT("PawnNetInput: Doing large shift to sim offset, AvgWorstTime: %f"), AvgWorstRemainingTime); // record 0x148679f80
		Offset = (double)-Diff;
	}
	else
	{
		Offset = Diff > 0.f ? -0.0015874285714285714 : 0.0015874285714285714; // 0x14867aee0 / 0x14867ae68
		UE_LOG(LogTemp, Display, TEXT("PawnNetInput: Doing small shift to sim offset, AvgWorstTime: %f Shifting by %f"), AvgWorstRemainingTime, Offset); // record 0x14867a020
	}
	BallSimManager->AddTimeOffset(Offset);  // 0x1454eae00
	RollbackManager->AddTimeOffset(Offset); // 0x1454ead60
}

// native thunk 0x145329580
void UA2PawnNetInputComponent::Client_SendOtherPlayerInputs_Implementation(uint8 PlayerIndex, const FBallSimPlayerInputs& Inputs)
{
	// impl 0x1454f1510: another player's input, relayed by the server.
	if (!EnsureManagers())
	{
		return;
	}
	AVRPawn* Other = AVRPawn::GetPlayerByID(GetWorld(), PlayerIndex); // 0x1455b26f0
	if (IsValid(Other))
	{
		FBallSimPlayerInputs Input = Inputs;
		bool bReplacedReal = false;
		Other->NetInputComponent->AddInput(Input, false, bReplacedReal); // +0x1668
	}
}

// native thunk 0x145329a80
void UA2PawnNetInputComponent::OnRep_LatestInput()
{
	// 0x1454ffb00
	if (bManagersFound && GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		TrimInputBuffer(BallSimManager->Frame);
		bool bReplacedReal = false;
		AddInput(LatestInput, false, bReplacedReal);
	}
}

// native thunk 0x14532a150
void UA2PawnNetInputComponent::Server_NewSubmitInputs_Implementation(const TArray<FRollbackPlayerInputs>& Inputs)
{
	// impl 0x14550f5d0: the NewInputBuffer twin of Server_SubmitInputs.
	if (!IsValid(Pawn)) // +0x2C0
	{
		return;
	}
	for (int32 Index = 0; Index < Inputs.Num(); ++Index)
	{
		FRollbackPlayerInputs Input = Inputs[Index]; // 0x1D0-byte copy
		if (Index != Inputs.Num() - 1)
		{
			Input.bMissedInputCaughtInBuffer = true; // +0x04; shipping also bumps an engine counter (0x1436917e0)
		}
		Input.Quantize(); // inlined 0x14550ed10
		bool bReplacedReal = false;
		AddNewInput(Input, false, bReplacedReal); // 0x1454fc7d0
		if (!bReplacedReal && RemainingTimeWarmup <= RemainingTimeReportTimer) // +0xD4, +0xF8
		{
			WorstRemainingTimes.Add((float)((double)(Input.CommandFrame - RollbackManager->Frame - 1) * 0.011112)); // +0xE8, +0xB0 -> +0x2B8
		}
	}
	if (NewInputBuffer.Num() <= 0) // +0x2B0
	{
		return;
	}
	const FRollbackPlayerInputs& Newest = NewInputBuffer.Last();
	if (Newest.CommandFrame == NewLatestInput.CommandFrame) // +0x430
	{
		return;
	}
	NewLatestInput = Newest;
	// TODO(ida31419 0x14550f9b6): shipping then walks RollbackManager's simulation map (+0x2C0, TMap<int32, simulation>, 0xA8-byte
	// elements, players TArray<UA2RollbackPlayer*> at element +0x80) for the simulation holding Pawn->RollbackPlayerComponent and sends
	// NewLatestInput as FFastRollbackPlayerInputs to every other player in it (Client_NewSendOtherPlayerInputs 0x145327cb0, PlayerIndex
	// +0x16FB). That map is filled only from the replicated CurrentRollbackSimulationOutline (0x145519e90, client side), which no 31419
	// code writes, so on the server it is always empty and the relay never runs. The map itself is not reconstructed.
}

// native thunk 0x14532a860
void UA2PawnNetInputComponent::Server_SubmitInputs_Implementation(const TArray<FBallSimPlayerInputs>& Inputs)
{
	// impl 0x14550fe00
	if (!IsValid(Pawn))
	{
		return;
	}
	for (int32 Index = 0; Index < Inputs.Num(); ++Index)
	{
		FBallSimPlayerInputs Input = Inputs[Index];
		if (Index != Inputs.Num() - 1)
		{
			Input.bMissedInputCaughtInBuffer = true; // shipping also bumps an engine counter (0x1436917e0)
		}
		ABallSimManager::QuantizeBallSimVectorBits(Input.Head.Position, 3); // 0x1455019f0
		ABallSimManager::QuantizeBallSimVectorBits(Input.Head.Velocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.Head.InstantVelocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.LeftHand.Position, 3);
		ABallSimManager::QuantizeBallSimVectorBits(Input.LeftHand.Velocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.LeftHand.InstantVelocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.RightHand.Position, 3);
		ABallSimManager::QuantizeBallSimVectorBits(Input.RightHand.Velocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.RightHand.InstantVelocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.RootPos, 3);
		ABallSimManager::QuantizeBallSimVectorBits(Input.HMDVelocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.BaseVelocity, 0);
		ABallSimManager::QuantizeBallSimVectorBits(Input.BodyPos, 0);
		bool bReplacedReal = false;
		AddInput(Input, false, bReplacedReal); // 0x1454eaa60
		if (!bReplacedReal && RemainingTimeWarmup <= RemainingTimeReportTimer)
		{
			// How far ahead of the simulation the input arrived.
			WorstRemainingTimes.Add((float)((double)(Input.CommandFrame - BallSimManager->Frame - 1) * 0.011112));
		}
	}
	if (InputBuffer.Num() <= 0)
	{
		return;
	}
	const FBallSimPlayerInputs& Newest = InputBuffer.Last();
	if (Newest.CommandFrame == LatestInput.CommandFrame)
	{
		return;
	}
	LatestInput = Newest; // +0x2C8
	// Relay it to the other players of the first simulation we are in.
	for (TPair<int32, FBallSimulation>& Pair : BallSimManager->Simulations) // +0x448
	{
		if (!Pair.Value.PlayerIndexes.Contains(Pawn->PlayerIndex)) // +0x16FB
		{
			continue;
		}
		for (const FBallSimPlayer& Player : Pair.Value.Players)
		{
			if (Player.Pawn.IsValid() && Player.Pawn.Get() != Pawn)
			{
				Player.Pawn.Get()->NetInputComponent->Client_SendOtherPlayerInputs(Pawn->PlayerIndex, LatestInput); // thunk 0x145327e70
			}
		}
		return;
	}
}

// CL 31419 0x1454f9a80
void UA2PawnNetInputComponent::Init(AVRPawn* InPawn)
{
	Pawn = InPawn; // +0x2C0
	WorstRemainingTimes.Reserve(100); // +0xE8 (shipping grows only when Max < 100)
}

// CL 31419 0x1454fc040
void UA2PawnNetInputComponent::TickInput(float DeltaSeconds)
{
	if (Pawn == nullptr || !EnsureManagers())
	{
		return;
	}
	if (Pawn->GetLocalRole() == ROLE_Authority)
	{
		// Report the average input lead time to the owning client every RemainingTimeReportInterval seconds.
		RemainingTimeReportTimer += DeltaSeconds; // +0xF8
		if (WorstRemainingTimes.Num() > MinRemainingTimeSamples && RemainingTimeReportTimer > RemainingTimeReportInterval)
		{
			RemainingTimeReportTimer = 0.f;
			float Sum = 0.f;
			for (const float Sample : WorstRemainingTimes)
			{
				Sum += Sample;
			}
			Client_ReportRollbackAvgWorstRemainingTime(Sum / (float)WorstRemainingTimes.Num()); // 0x145327e20
			WorstRemainingTimes.Empty();
		}
		// Every 64 ticks: which of the last 63 frames' inputs were missed (or only caught up from the buffer).
		if (++MissedInputsReportCounter >= 64)
		{
			MissedInputsReportCounter = 0;
			const int32 ServerFrame = BallSimManager->Frame;
			uint64 Missed = 0;
			uint64 MissedInBuffer = 0;
			for (const FBallSimPlayerInputs& Input : InputBuffer)
			{
				const int32 Age = ServerFrame - Input.CommandFrame;
				if ((uint32)(Age - 1) <= 62)
				{
					if (Input.bMissedInput)
					{
						Missed |= 1ull << Age;
					}
					if (Input.bMissedInputCaughtInBuffer)
					{
						MissedInBuffer |= 1ull << Age;
					}
				}
			}
			if (Missed != 0 || MissedInBuffer != 0)
			{
				Client_ReportMissedInputs(ServerFrame, (uint32)GFrameCounter, Missed, MissedInBuffer); // 0x145327db0, qword 0x1497f3790
			}
			WorstRemainingTimes.Empty();
		}
	}
	if (Pawn->IsLocallyControlled()) // vtable +0x7D8
	{
		if (MissedInputsReportFrame != -1 && BallSimManager->Frame > MissedInputsReportFrame + 180)
		{
			MissedInputsReportFrame = -1;
			MissedInputsReported = 0;
			MissedInputsInBufferReported = 0;
		}
		// One input per ball-sim step this frame will run (the manager's clock plus this frame's delta), at most 11.
		int32 Steps = 0;
		float Remaining = (float)((double)GetWorld()->DeltaTimeSeconds + BallSimManager->TimeAccumulator); // +0x2F8
		if (!BallSimManager->bSendSimResults && Remaining > 0.f)
		{
			Steps = 1;
			Remaining = (float)((double)Remaining - 0.011112);
		}
		if (Remaining > 0.011112)
		{
			do
			{
				++Steps;
				Remaining = (float)((double)Remaining - 0.011112);
			}
			while (Steps <= 10 && Remaining > 0.011112);
		}
		for (int32 Step = 0; Step < Steps; ++Step)
		{
			GenerateInput(LocalCurrentInputs, BallSimManager->Frame + Step + 1); // +0x128, 0x1454f57e0
			bool bReplacedReal = false;
			AddInput(LocalCurrentInputs, false, bReplacedReal);
			if ((double)PendingInputs.Num() > MaxPendingInputs - 1.0)
			{
				PendingInputs.RemoveAt(0);
			}
			PendingInputs.Add(LocalCurrentInputs);
		}
		if (GetOwner()->GetLocalRole() != ROLE_Authority && BallSimManager->LocalSimIndex >= 0) // +0x440
		{
			Server_SubmitInputs(PendingInputs); // 0x145328a50
		}
	}
	TrimInputBuffer(BallSimManager->Frame);
	TrimNewInputBuffer(RollbackManager->Frame); // +0x2B8
}

// CL 31419 0x1454f5650
bool UA2PawnNetInputComponent::EnsureManagers()
{
	if (bManagersFound)
	{
		return true;
	}
	if (BallSimManager == nullptr)
	{
		BallSimManager = Cast<ABallSimManager>(UGameplayStatics::GetActorOfClass(GetWorld(), ABallSimManager::StaticClass())); // 0x143909e20
	}
	if (RollbackManager == nullptr)
	{
		RollbackManager = Cast<AA2RollbackManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AA2RollbackManager::StaticClass()));
	}
	if (BallSimManager == nullptr || RollbackManager == nullptr)
	{
		return false;
	}
	bManagersFound = true;
	return true;
}

// CL 31419 0x1454f7d50
FBallSimPlayerInputs UA2PawnNetInputComponent::GetInputForFrame(int32 Frame, bool& bOutMissing, bool bServer)
{
	if (!EnsureManagers())
	{
		return FBallSimPlayerInputs(); // memset + 0x145326be0 (bOutMissing untouched)
	}
	bOutMissing = true;
	int32 Index = InputBuffer.Num() - 1;
	for (; Index >= 0; --Index)
	{
		if (InputBuffer[Index].CommandFrame == Frame)
		{
			bOutMissing = false;
			return InputBuffer[Index];
		}
		if (InputBuffer[Index].CommandFrame < Frame)
		{
			break;
		}
	}
	if (Index < 0 || InputBuffer[Index].CommandFrame <= 0)
	{
		return A2BallSim::DefaultInput(); // CommandFrame -1
	}
	// Missed: extrapolate the newest earlier input (and the one two before it, when recent enough).
	FBallSimPlayerInputs Result = InputBuffer[Index];
	const int32 FramesAhead = Frame - Result.CommandFrame;
	Result.CommandFrame = Frame;
	Result.bMissedInput = true; // shipping also bumps an engine counter (0x1436917d0)
	FBallSimPlayerInputs Previous = A2BallSim::DefaultInput();
	Previous.CommandFrame = 0; // shipping's local is memset, then only the rotations are set
	int32 Gap = 0;
	if (InputBuffer.Num() > 2 && Index >= 2)
	{
		Previous = InputBuffer[Index - 2];
		Gap = Frame - Previous.CommandFrame;
		if (Gap >= 5)
		{
			Gap = 0;
		}
	}
	A2BallSim::ExtrapolateInput(Result, FramesAhead, Previous, Gap); // 0x1454f4f50
	if (bServer)
	{
		bool bReplacedReal = false;
		AddInput(Result, true, bReplacedReal); // the server keeps what it simulated with
	}
	return Result;
}

// CL 31419 0x1454fc7d0
bool UA2PawnNetInputComponent::AddNewInput(FRollbackPlayerInputs& Input, bool bOverwrite, bool& bOutReplacedReal)
{
	bOutReplacedReal = false;
	if (!EnsureManagers())
	{
		return false;
	}
	const int32 Frame = RollbackManager->Frame; // +0xB0, +0x2B8
	if (FMath::Abs(Frame - Input.CommandFrame) > 100)
	{
		return false;
	}
	TrimNewInputBuffer(Frame); // 0x1454fcf60
	Input.Quantize(); // 0x14550ed10
	for (int32 Index = 0; Index < NewInputBuffer.Num(); ++Index) // +0x2B0
	{
		if (NewInputBuffer[Index].CommandFrame == Input.CommandFrame)
		{
			if (!NewInputBuffer[Index].bMissedInput)
			{
				bOutReplacedReal = true;
			}
			if (bOverwrite)
			{
				NewInputBuffer[Index] = Input;
				return true;
			}
			return false;
		}
		if (NewInputBuffer[Index].CommandFrame > Input.CommandFrame)
		{
			NewInputBuffer.Insert(Input, Index); // 0x1454fa550
			return true;
		}
	}
	NewInputBuffer.Add(Input);
	return true;
}

// CL 31419 0x1454eaa60
bool UA2PawnNetInputComponent::AddInput(FBallSimPlayerInputs& Input, bool bOverwrite, bool& bOutReplacedReal)
{
	bOutReplacedReal = false;
	if (!EnsureManagers())
	{
		return false;
	}
	const int32 Frame = BallSimManager->Frame;
	if (FMath::Abs(Frame - Input.CommandFrame) > 100)
	{
		return false;
	}
	TrimInputBuffer(Frame);
	A2BallSim::QuantizeInput(Input, true); // 0x14550ebd0
	for (int32 Index = 0; Index < InputBuffer.Num(); ++Index)
	{
		if (InputBuffer[Index].CommandFrame == Input.CommandFrame)
		{
			if (!InputBuffer[Index].bMissedInput)
			{
				bOutReplacedReal = true;
			}
			if (bOverwrite)
			{
				InputBuffer[Index] = Input;
				return true;
			}
			return false;
		}
		if (InputBuffer[Index].CommandFrame > Input.CommandFrame)
		{
			InputBuffer.Insert(Input, Index); // 0x1454fa430
			return true;
		}
	}
	InputBuffer.Add(Input);
	return true;
}

// CL 31419 0x1454f57e0
void UA2PawnNetInputComponent::GenerateInput(FBallSimPlayerInputs& Input, int32 Frame)
{
	static constexpr float VelocityWindow = 0.022222223f; // two 90 Hz frames
	Input.RootPos = Pawn->GetActorLocation();
	Input.RootRot.CompressedValue = ABallSimManager::CompressQuat(Pawn->GetActorQuat());

	// Hand contact points sit 1.5 back, 2 inward and 4 down from the hand components.
	const FTransform& LeftHand = Pawn->LeftHandLocal->GetComponentTransform();   // +0x1968
	const FTransform& RightHand = Pawn->RightHandLocal->GetComponentTransform(); // +0x1970
	Input.LeftHand.Position = LeftHand.GetTranslation() + LeftHand.GetRotation().RotateVector(FVector(-1.5, -2.0, -4.0));
	Input.LeftHand.Rotation.CompressedValue = ABallSimManager::CompressQuat(LeftHand.GetRotation());
	Input.LeftHand.Velocity = Pawn->HandPalmVelocitySamplers[0].GetTimeWeightedAverage(VelocityWindow); // +0x938, 0x14556c5a0
	Input.LeftHand.InstantVelocity = Pawn->HandPalmVelocitySamplers[0].GetLatest();                    // 0x14556f090
	Input.RightHand.Position = RightHand.GetTranslation() + RightHand.GetRotation().RotateVector(FVector(-1.5, 2.0, -4.0));
	Input.RightHand.Rotation.CompressedValue = ABallSimManager::CompressQuat(RightHand.GetRotation());
	Input.RightHand.Velocity = Pawn->HandPalmVelocitySamplers[1].GetTimeWeightedAverage(VelocityWindow); // +0x978
	Input.RightHand.InstantVelocity = Pawn->HandPalmVelocitySamplers[1].GetLatest();

	Input.Head.Position = Pawn->GetActorLocation();
	Input.Head.Rotation.CompressedValue = ABallSimManager::CompressQuat(Pawn->headLocal->GetComponentQuat()); // +0x1960
	Input.Head.Velocity = Pawn->VelocitySampler720.GetTimeWeightedAverage(VelocityWindow); // +0x7B8
	Input.Head.InstantVelocity = Pawn->VelocitySampler720.GetLatest();

	// Body: the renderer's ChestColliderSocket (space 1) placed by the actor transform.
	FMatrix ChestMatrix = FMatrix::Identity;
	// Deviation (kept from CL 22284): shipping passes the renderer's instance id unchecked; before the chassis is applied it is -1.
	UA2AnimationSubsystem* AnimationSubsystem = GetWorld()->GetSubsystem<UA2AnimationSubsystem>();
	const APlayerRenderer* BodyRenderer = Pawn->GetRenderer(); // 0x1455b3510
	if (AnimationSubsystem != nullptr && BodyRenderer != nullptr && BodyRenderer->AnimationInstanceId != -1)
	{
		AnimationSubsystem->GetSocketMatrix(BodyRenderer->AnimationInstanceId, FName(TEXT("ChestColliderSocket")), 1, ChestMatrix); // renderer +0x92C
	}
	ChestMatrix.RemoveScaling(); // 0x1410abe00
	const FTransform ActorTransform = Pawn->GetActorTransform();
	Input.BodyPos = ActorTransform.TransformPosition(ChestMatrix.GetOrigin());
	Input.BodyRot.CompressedValue = ABallSimManager::CompressQuat(ActorTransform.GetRotation() * ChestMatrix.ToQuat());

	Input.HMDVelocity = Pawn->VelocitySampler760.GetTimeWeightedAverage(VelocityWindow); // +0x7F8
	Input.BaseVelocity = Pawn->PawnVelocity; // 0x1455b3bd0 (+0xBD0)
	Input.CommandFrame = Frame;
	Input.bMissedInputCaughtInBuffer = false;
	Input.bMissedInput = false;
}

// CL 31419 0x14550adf0
void UA2PawnNetInputComponent::TrimInputBuffer(int32 Frame)
{
	const int32 Oldest = Frame - A2BallSim::HistoryFrames(InputHistorySeconds);
	for (int32 Index = InputBuffer.Num() - 1; Index >= 0; --Index)
	{
		if (InputBuffer[Index].CommandFrame <= Oldest)
		{
			InputBuffer.RemoveAt(Index, 1, false);
		}
	}
}

// CL 31419 0x1454fcf60
void UA2PawnNetInputComponent::TrimNewInputBuffer(int32 Frame)
{
	const int32 Oldest = Frame - A2BallSim::HistoryFrames(InputHistorySeconds);
	for (int32 Index = NewInputBuffer.Num() - 1; Index >= 0; --Index)
	{
		if (NewInputBuffer[Index].CommandFrame <= Oldest)
		{
			NewInputBuffer.RemoveAt(Index, 1, false);
		}
	}
}
