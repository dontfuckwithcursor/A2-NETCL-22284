// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "UImGuiDebuggable.h"
#include "ABallSimManager.generated.h"

namespace A2BallSim
{
	/** shipping 0x145370bd0 (51 callers): FA2CompressedQuat -> FQuat (defined in ABallSimManagerSimulate.cpp). */
	FQuat DecompressQuat(uint32 Packed);
}

class UBallSimReplayManager;
class ADiscEntity;
class AVRPawn;
class UPrimitiveComponent;
class UPropMovementComponent;

/** shipping byte 0x149d7bd9c: set while a recording ball sim ticks a prop's movement (SimulateFrame). */
extern A2_API bool GBallSimRecording;
class UCurveFloat;
class UOfflineBallSimSubsystem;
class USceneComponent;

// shipping size 0x498
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ABallSimManager : public AActor, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	// CL 31419 layout (ctor 0x1454e4b40). +0x2A0..+0x2BF = IImGuiDebuggable base (0x20 bytes).
	int32 Unknown2B8 = 4;          // shipping +0x2C0
	uint8 Pad_02BC[0x4] = {};
	double Unknown2C0 = 0.01;      // shipping +0x2C8
	double Unknown2C8 = 0.01;      // shipping +0x2D0
	double Unknown2D0 = 0.5;       // shipping +0x2D8
	float Unknown2D8 = 0.98f;      // shipping +0x2E0
	float Unknown2DC = 0.95f;      // shipping +0x2E4
	int32 Unknown2E0 = 2;          // shipping +0x2E8
	int32 Unknown2E4 = 5;          // shipping +0x2EC
	/** shipping +0x2F0: the shared command frame of every simulation (CL 31419; 22284 kept one per FBallSimulation). */
	int32 Frame = 0;
	uint8 Pad_02F4[0x4] = {};
	/** shipping +0x2F8: unstepped time; one frame per BallSim::FixedStep (Tick). */
	double TimeAccumulator = 0.0;
	UPROPERTY()
	TObjectPtr<UOfflineBallSimSubsystem> OfflineBallSimSubsystem; // 0x0300
	int32 Unknown2F8 = -1;         // shipping +0x308
	uint8 Pad_02FC[0x4] = {};
	UPROPERTY(Replicated)
	TArray<FBallSimulationOutline> SimulationsOutline; // 0x0310
	UPROPERTY(ReplicatedUsing=OnRep_Stats)
	FBallSimManagerStats Stats; // 0x0320
	uint8 Pad_0334[0x4] = {};
	UPROPERTY(EditDefaultsOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> Root; // 0x0338
	UPROPERTY()
	TObjectPtr<UCurveFloat> PropHitHandSpeedRestitutionCurve; // 0x0340
	int32 Unknown348 = 0;          // shipping +0x348
	uint8 Pad_034C[0x4] = {};
	UPROPERTY()
	TObjectPtr<UBallSimReplayManager> ReplayManager; // 0x0350

	ABallSimManager();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;

	// shipping static (0x149d7c588): first manager's PropHitHandSpeedRestitutionCurve, shared globally.
	static UCurveFloat* GPropHitHandSpeedRestitutionCurve;

	uint8 Pad_0398[0x28] = {};     // shipping +0x358..+0x37F (zeroed by the ctor, not identified)
	/** shipping +0x380: recorded replay frames the verification sim (SimIndex 999) is checked against (104-byte pairs). */
	TMap<int32, FBallSimReplayFrame> VerificationFrames;
	bool bVerifyingReplay = false; // shipping +0x3D0 (PostSimulationTick steps sim 999 while set; cleared on a mismatch)
	bool bVerificationDiffLogged = false; // shipping +0x3D1
	bool bSendSimResults = false;  // shipping +0x3D2 (Tick: set on the server; stats are kept and each sim's last state is sent to its players)
	uint8 Pad_0413[0x5] = {};
	// shipping +0x3D8..+0x430: pointers into the A2 config block (ctor 0x1454e4b40)
	const bool* CfgRollbackClientVerification = nullptr;          // +0x3D8
	const bool* CfgRollbackClientRecord = nullptr;                // +0x3E0
	const bool* CfgDoRollbackCombineVel = nullptr;                // +0x3E8
	const bool* CfgDoRollbackAlwaysPushback = nullptr;            // +0x3F0
	const float* CfgRollbackAlwaysPushbackPct = nullptr;          // +0x3F8
	const bool* CfgEnableBallControlHandling = nullptr;           // +0x400
	const bool* CfgEnableBallPaddleHandling = nullptr;            // +0x408
	const bool* CfgDoRollbackPlayerPushback = nullptr;            // +0x410
	const float* CfgRollbackPlayerPushbackPct = nullptr;          // +0x418
	const float* CfgRollbackPushbackBallSlowdown = nullptr;       // +0x420
	const float* CfgRollbackPushbackClamp = nullptr;              // +0x428
	const float* CfgRollbackPushbackDisableContactTime = nullptr; // +0x430
	int32 Unknown478 = 20;         // shipping +0x438
	float Unknown47C = 200.f;      // shipping +0x43C
	int32 LocalSimIndex = -1;      // shipping +0x440 (SimIndex of the client sim the local player is in, -1 when none)
	uint8 Pad_0484[0x4] = {};
	/** shipping +0x448: running simulations keyed by SimIndex (256-byte pairs; the offline sim uses UOfflineBallSimSubsystem::OfflineSimIndex). */
	TMap<int32, FBallSimulation> Simulations;

	/** shipping 0x1454689b0[22284]: the simulation for SimIndex, or null. */
	FBallSimulation* FindSimulation(int32 SimIndex);
	/** shipping 0x1454ee790: creates (or rebuilds) simulation SimIndex for the given players and disc (CL 31419 takes the disc actor). */
	void CreateOrUpdateSimulation(int32 SimIndex, int32 Version, const TArray<uint8>& InPlayerIndexes, ATicketManager* TicketMan, ADiscEntity* Disc, uint8 LocalPlayerIndex);
	/** shipping 0x1454f3650: gives the sim's discs back to normal physics and removes the simulation. */
	void RemoveSimulation(int32 SimIndex);
	/** shipping 0x1454eae00: shifts the manager clock by Offset seconds, re-deriving the frame when the shift exceeds half a second. */
	void AddTimeOffset(double Offset);

	/** shipping 0x1454599b0[22284]: queues a player's (quantized) input, sorted by frame; inputs more than 100 frames off are dropped.
	 *  bOutAlreadyHadInput is set when a real (not missed) input for that frame was already queued. */
	bool AddPlayerInput(int32 SimIndex, uint8 PlayerIndex, FBallSimPlayerInputs Input, bool bOverwrite, bool& bOutAlreadyHadInput);
	/** shipping 0x145477a90[22284]: keeps State as the sim's pending server state unless a newer one is already pending. */
	void SetPendingServerState(int32 SimIndex, const FBallSimState& State);
	/** shipping 0x145465650[22284] */
	int32 GetSimulationFrame(int32 SimIndex) const;

	/** shipping 0x145327f80: smallest-three quaternion packing (2-bit index, three 10-bit components in +-0.707). */
	static uint32 CompressQuat(const FQuat& Quat);
	/** shipping 0x1455019f0: rounds each component to a multiple of 1 / 2^Bits. */
	static void QuantizeBallSimVectorBits(FVector& Vector, int32 Bits);

protected:
	/** shipping 0x14547f7a0[22284]: advances simulation SimIndex by one frame (bNoAdvance re-simulates the current frame without new inputs or a
	 *  recorded state; bReplaying skips the renderer easing). */
	void SimulateFrame(int32 SimIndex, FBallSimulation& Sim, double DeltaTime, bool bReplaying, bool bNoAdvance);
	/** shipping 0x145475160[22284] (see ABallSimManagerSimulate.cpp). */
	void SolveContact(FBallSimContactState& Contact, FBallSimOfflineContactState& Offline, const FBallSimContactState& PreviousContact,
		const FVector& PlayerVelocity, float DeltaTime, UPropMovementComponent* Prop, UPrimitiveComponent* Ball, ADiscEntity* Disc, double SimTime,
		FVector& OutPlayerPush, FVector& OutPlayerPushback, FVector& OutRelativeVelocity, FVector& OutBallVelocity, bool bCombineVelocity, bool bPushback,
		float PushbackPercentage, bool bControlHandling, bool bPaddleHandling);
	/** shipping 0x145466880[22284]: the player's input for Frame, or an extrapolation of the newest one (bOutMissing). */
	FBallSimPlayerInputs GetInputForFrame(int32 SimIndex, uint8 PlayerIndex, int32 Frame, bool& bOutMissing);
	/** shipping 0x145459830[22284]: ball-hit pushback on a pawn (speed capped at max(current speed, MaxSpeed)). */
	void ApplyBallPushback(AVRPawn* Pawn, const FVector& Impulse, float MaxSpeed);
	/** shipping 0x14548fc40[22284] (ABallSimManagerSimulate.cpp). */
	bool ApplyServerState(int32 SimIndex, const FBallSimState& ServerState);
	/** shipping 0x145468a50[22284] */
	FBallSimState GetStateForFrame(int32 SimIndex, int32 Frame);
	/** shipping 0x14547f050[22284] */
	bool RestoreState(int32 SimIndex, int32 Frame, const FBallSimState& State, bool bTruncate);
	/** shipping 0x14547f4d0[22284] */
	void RewindAndResimulate(int32 SimIndex, int32 Frame, const FBallSimState& State);
	/** shipping 0x145489c20[22284]: per-tick work after all sims have stepped. */
	void PostSimulationTick(float DeltaSeconds);

	// shipping 0x14545bd80[22284]: bound to a looping timer in BeginPlay on listen servers. (ABallSimManagerSimulate.cpp)
	void OnListenServerTimer();
	/** shipping 0x14545e3b0[22284] */
	bool IsServerSimulationValid(const ATicketManager* TicketMan, const TArray<UPrimitiveComponent*>& Balls) const;

	UFUNCTION()
	void OnRep_Stats(); // thunk 0x14531db40
public:
	/** 0x1454f37e0 (non-reflected, name INFERRED): after a hard tackle, the player's ball collision is switched off for Duration. */
	void DisablePlayerBallCollision(uint8 PlayerIndex, float Duration, float TimeThreshold);
};
