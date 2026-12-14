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
	UPROPERTY(Transient)
	TObjectPtr<ABallSimManager> BallSimManager; // 0x00A8
	UPROPERTY(Transient)
	TObjectPtr<AA2RollbackManager> RollbackManager; // 0x00B0

	// shipping +0xE8 (non-reflected, 4-byte elements; reserved to 100 by Init 0x1454f9a80). Type and name INFERRED; other users not identified.
	TArray<int32> InputFrameBuffer;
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
