// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2PawnNetInputComponent.generated.h"

class AA2RollbackManager;
class ABallSimManager;
class AVRPawn;

// shipping size 0x600
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PawnNetInputComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UA2PawnNetInputComponent(); // 0x1454e5fa0
	UPROPERTY(Transient)
	TObjectPtr<ABallSimManager> BallSimManager; // 0x00A8
	UPROPERTY(Transient)
	TObjectPtr<AA2RollbackManager> RollbackManager; // 0x00B0

	// Non-reflected members (CL 31419 ctor 0x1454e5fa0; names INFERRED from their use)
	uint8 MissedInputsReported = 0;          // shipping +0xB8 (Client_ReportMissedInputs: number of missed inputs)
	uint8 MissedInputsInBufferReported = 0;  // shipping +0xB9
	int32 MissedInputsReportFrame = 0;       // shipping +0xBC (cleared to -1 180 frames later)
	double TargetRemainingTime = 0.022;      // shipping +0xC0 (Client_ReportRollbackAvgWorstRemainingTime target)
	double MaxPendingInputs = 3.0;           // shipping +0xC8 (PendingInputs keeps at most this many)
	int32 MinRemainingTimeSamples = 10;      // shipping +0xD0
	float RemainingTimeWarmup = 0.2f;        // shipping +0xD4 (samples are only taken once the report timer passed it)
	float RemainingTimeReportInterval = 1.5f;// shipping +0xD8
	double InputHistorySeconds = 0.5;        // shipping +0xE0 (inputs older than this many seconds of frames are dropped)
	TArray<float> WorstRemainingTimes;       // shipping +0xE8 (reserved to 100 by Init 0x1454f9a80)
	float RemainingTimeReportTimer = 0.f;    // shipping +0xF8
	int32 MissedInputsReportCounter = 0;     // shipping +0xFC (report every 64 ticks)
	bool bManagersFound = false;             // shipping +0x100 (EnsureManagers)
	TArray<FBallSimPlayerInputs> PendingInputs; // shipping +0x108 (the newest local inputs, sent with Server_SubmitInputs)
	UPROPERTY(Transient)
	FBallSimPlayerInputs LocalCurrentInputs; // 0x0128
	UPROPERTY(Transient)
	TArray<FBallSimPlayerInputs> RawInputs; // 0x0290
	UPROPERTY(Transient)
	TArray<FBallSimPlayerInputs> InputBuffer; // 0x02A0
	UPROPERTY(Transient)
	TArray<FRollbackPlayerInputs> NewInputBuffer; // 0x02B0
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> Pawn; // 0x02C0

	/** CL 31419 0x1454f9a80 (name INFERRED; caller AVRPawn::BeginPlay): Pawn = InPawn; the +0xE8 buffer reserves 100 entries. */
	void Init(AVRPawn* InPawn);
	/** CL 31419 0x1454fc040 (name INFERRED; caller AVRPawn::Tick on the authority or the owning client): reports rollback timing
	 *  and missed-input bitmasks to the client, generates one FBallSimPlayerInputs per elapsed 1/90 s ball-sim step for the local
	 *  pawn, sends them with Server_SubmitInputs and trims the received input buffers. */
	void TickInput(float DeltaSeconds);
	/** CL 31419 0x1454f5650 (name INFERRED): finds the ABallSimManager (+0xA8) and AA2RollbackManager (+0xB0) once both exist. */
	bool EnsureManagers();
	/** CL 31419 0x1454f7d50: the input for Frame, or (bOutMissing) the newest earlier one extrapolated to it; the server keeps the extrapolation. */
	FBallSimPlayerInputs GetInputForFrame(int32 Frame, bool& bOutMissing, bool bServer);
	/** CL 31419 0x1454eaa60: quantizes Input and inserts it in frame order (an existing frame is only replaced with bOverwrite);
	 *  bOutReplacedReal is set when that frame already held a real (not missed) input. */
	bool AddInput(FBallSimPlayerInputs& Input, bool bOverwrite, bool& bOutReplacedReal);
	/** CL 31419 0x1454fc7d0 (name INFERRED): AddInput for NewInputBuffer, against the rollback manager's frame. */
	bool AddNewInput(FRollbackPlayerInputs& Input, bool bOverwrite, bool& bOutReplacedReal);
	/** CL 31419 0x1454f57e0: samples the pawn's head, hands, chest and velocities into Input for Frame. */
	void GenerateInput(FBallSimPlayerInputs& Input, int32 Frame);
	/** CL 31419 0x14550adf0: drops inputs at least InputHistorySeconds of frames older than Frame. */
	void TrimInputBuffer(int32 Frame);
	/** CL 31419 0x1454fcf60: the same for NewInputBuffer (rollback manager frames). */
	void TrimNewInputBuffer(int32 Frame);
	UPROPERTY(ReplicatedUsing=OnRep_LatestInput)
	FBallSimPlayerInputs LatestInput; // 0x02C8
	UPROPERTY()
	FRollbackPlayerInputs NewLatestInput; // 0x0430

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(Client, Unreliable)
	void Client_NewSendOtherPlayerInputs(uint8 PlayerIndex, const FFastRollbackPlayerInputs& FastInputs); // thunk 0x145329290
	UFUNCTION(Client, Unreliable)
	void Client_ReportMissedInputs(uint32 CommandFrame, uint32 ServerFrame, uint64 MissedInputs, uint64 MissedInputsInBuffer); // thunk 0x1453293a0
	UFUNCTION(Client, Unreliable)
	void Client_ReportRollbackAvgWorstRemainingTime(double AvgWorstRemainingTime); // thunk 0x1453294f0
	UFUNCTION(Client, Unreliable)
	void Client_SendOtherPlayerInputs(uint8 PlayerIndex, const FBallSimPlayerInputs& Inputs); // thunk 0x145329580
	UFUNCTION()
	void OnRep_LatestInput(); // thunk 0x145329a80
	UFUNCTION(Server, Unreliable)
	void Server_NewSubmitInputs(const TArray<FRollbackPlayerInputs>& Inputs); // thunk 0x14532a150
	UFUNCTION(Server, Unreliable)
	void Server_SubmitInputs(const TArray<FBallSimPlayerInputs>& Inputs); // thunk 0x14532a860
};
