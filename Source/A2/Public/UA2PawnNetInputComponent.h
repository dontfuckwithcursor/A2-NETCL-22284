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
