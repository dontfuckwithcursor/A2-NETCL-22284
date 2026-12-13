// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2RollbackPlayer.generated.h"

class AVRPawn;
class UA2PawnNetInputComponent;
class URollbackGrabberRef;
class URollbackPlayerConfig;
class USphereComponent;

// shipping size 0x1100
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2RollbackPlayer : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	FRollbackPlayerState State; // 0x00B0
	UPROPERTY(Transient)
	TArray<FRollbackPlayerState> PastStates; // 0x0FC0
	UPROPERTY(Transient)
	FRollbackPlayerOfflineState OfflineState; // 0x0FD0
	UPROPERTY(Transient)
	bool bNeedsRollbackResim = false; // 0x0FE0
	UPROPERTY(Transient)
	TObjectPtr<URollbackPlayerConfig> Config; // 0x0FE8
	UPROPERTY(Transient)
	TObjectPtr<URollbackGrabberRef> LeftGrabberRef; // 0x0FF0
	UPROPERTY(Transient)
	TObjectPtr<URollbackGrabberRef> RightGrabberRef; // 0x0FF8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RootCollision; // 0x1000
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RightHandCollision; // 0x1008
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Transient, Instanced, Category="A2")
	TObjectPtr<USphereComponent> LeftHandCollision; // 0x1010
	UPROPERTY()
	FSafeMoveUtil LeftHandMoveUtil; // 0x1018
	UPROPERTY()
	FSafeMoveUtil RightHandMoveUtil; // 0x1030
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2PawnNetInputComponent> NetInputComponent; // 0x1048
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> Pawn; // 0x1050
	UPROPERTY()
	FSafeMoveUtil SafeMoveUtil; // 0x1058
	UPROPERTY()
	FA2RollbackPaddleMovement PaddleMovement; // 0x1070
	UPROPERTY()
	FA2RollbackThrusterMovement ThrusterMovement; // 0x1080
	UPROPERTY()
	FA2RollbackGravityMovement GravityMovement; // 0x1090
	UPROPERTY()
	FA2RollbackBigChinMovement BigChinMovement; // 0x10A0
	UPROPERTY()
	FA2RollbackTurnMovement TurnMovement; // 0x10B0
	UPROPERTY()
	FA2RollbackGrabbingMovement GrabbingMovement; // 0x10C0
	UPROPERTY()
	FA2RollbackClimbingMovement ClimbingMovement; // 0x10E8

	float HandsSlipperyTimer = 0.f; // shipping +0xC4C (AVRPawn::MakeHandsSlipperyFor 0x1455b84b0 keeps the max when the rollback flag is set)
};
