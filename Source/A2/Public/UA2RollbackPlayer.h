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
	/** CL 31419 ctor 0x145338790: Byte0A8 = 1, State zeroed then default-constructed (0x145339bd0), module vptrs, Grabbing tuning. */
	UA2RollbackPlayer();

	bool Byte0A8 = true; // +0xA8 (ctor stores 1; first byte after UActorComponent)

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

	/** vtable slot 119 (UActorComponent::OnComponentDestroyed), 0x14552b8b0: Super, then DestroyComponent on the root, left and right
	 *  collision spheres (+0x1000, +0x1010, +0x1008). */
	virtual void OnComponentDestroyed(bool bDestroyingHierarchy) override;

	/** New vtable slot 149, 0x145550d10 (name INFERRED): one fixed simulation step of this player for Sim's CommandFrame. */
	virtual void Simulate(FRollbackSimulation& Sim, double DT, double WorldTime, const FRollbackPlayerInputs& Input);
	/** New vtable slot 150, 0x14554b700 (name INFERRED): drops the PastStates at or after Frame, restores State from NewState and
	 *  records it; unless bSkipCollisionMove, moves the left/right/root spheres to the restored positions. */
	virtual void RollbackToState(int32 Frame, const FRollbackPlayerState& NewState, bool bSkipCollisionMove);

	/** 0x145531820 (caller AVRPawn::BeginPlay 0x1455a75d0): binds the pawn and its input component, creates the config object, the
	 *  collision spheres and the push-off curve, seeds State from the pawn root and initialises the movement modules. */
	void Init(AVRPawn* InPawn, UA2PawnNetInputComponent* InNetInputComponent);
	/** 0x145529f00 (name INFERRED): creates RootCollision (FastPawn, radius 10) and the two hand spheres (Pawn profile, radius from
	 *  Config) plus the grabber refs. */
	void CreateCollisions();
	/** 0x145524460 (name INFERRED): places the pawn (swept SetActorLocation, else teleport) and its head / hand scene components
	 *  from From -> To at Alpha (the local tick passes State, State, 1.0f). */
	void ApplyStateToPawn(const FRollbackPlayerState& From, const FRollbackPlayerState& To, float Alpha);
	/** 0x1455514f0 (name INFERRED): copies the input's HMD rotation and hand positions / rotations into State. */
	void ApplyInputHandStates(const FRollbackPlayerInputs& Input);
	/** 0x14552a650 (2 callers, name INFERRED): sweeps RootCollision by Delta, handles a hit, State.Position = root location. */
	FHitResult& MoveRoot(FHitResult& OutHit, const FVector& Delta);
	/** 0x1455313d0 (2 callers, name INFERRED): head bounce off what the root hit (relative to the hit component's velocity). */
	void HandleRootCollisionHit(const FHitResult& Hit);
	/** 0x1455551f0 (name INFERRED): rebuilds the four ball-sim contacts (head, left hand, right hand, body) from State and Input. */
	void UpdateContacts(const FRollbackPlayerInputs& Input);
	/** 0x145555720 (name INFERRED): one contact from a world transform and a local offset; with bAddDelta the position change is
	 *  pushed into Tracker first. */
	void UpdateContact(FBallSimContactState& Contact, const FTransform& Transform, const FVector& LocalOffset, bool bAddDelta,
		FA2RollbackVelocityTracker& Tracker, const FVector& ParentHMDVelocity, const FVector& PawnVelocity);
};
