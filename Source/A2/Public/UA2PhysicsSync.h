// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2PhysicsSync.generated.h"

class AA2PhysicsSyncHelper;
class AActor;
class AVRPawn;
class UA2LODComponent;
class UGrabbableComponent;
class UPrimitiveComponent;
class UPropMovementComponent;
class USceneComponent;

// shipping size 0x2E0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PhysicsSync : public UActorComponent
{
	GENERATED_BODY()
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state
	friend class AVRPawn; // Theo-approved: AVRPawn RPCs call OnRep_Data / ApplyServerData (shipping 0x145483b50, 0x145503050[22284])
	friend class UGrabComponent; // Theo-approved: UGrabComponent calls IsOwningActor (0x14547ce20) and the claim 0x145448600[22284]
	friend class ADiscEntity; // ADiscEntity::Freeze (0x1453f9240) calls SendDataIfChanged (0x145483c30) after SetOwnershipData
	friend class UPropMovementManagerComponent; // Theo-approved: UpdatePriorityProps (shipping 0x145493320) calls HasLocalAuthority 0x145430a70[22284]
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnServerReclaimOwnership);
	UPROPERTY()
	bool bMassTickEnabled = false; // 0x00A8
	UPROPERTY(Instanced)
	TObjectPtr<UPropMovementComponent> propMovement; // 0x00B0
	UPROPERTY(Instanced)
	TObjectPtr<UPrimitiveComponent> primitiveComp; // 0x00B8
	// Non-reflected state (shipping offsets)
	bool bAllowAuthorityOverride = false;      // shipping +0xBC: set while the prop is in a ball rollback simulation (SetInBallSim); ORed with HasLocalAuthority() in OnRep_Data
	bool bAllowSleep = true;                   // shipping +0xBD
	uint8 Pad_00BE[0x2] = {};
	UPROPERTY()
	float SleepDestroyTimer = 0.f; // 0x00C0
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Data, Category="A2")
	FReplicatedPhysicsObjectData PhysicsSyncRepData; // 0x00C8
	bool bRecentlyHeld = false;                // shipping +0x148 (held, or released <= 0.2s ago)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bForceLODSimOff = false; // 0x0159
	uint8 Pad_014A[0x2] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ForceLODSimOffAboveDistance = 0.f; // 0x015C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SleepBelowSpeed = 0.f; // 0x0160
	bool bFullyThrown = false;                 // shipping +0x154
	uint8 Pad_0155[0x3] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float FullyThrownAboveDistance = 0.f; // 0x0168
	uint8 Pad_015C[0x4] = {};
	double LastOwnershipTimestamp = 0.0;       // shipping +0x160
	double OwnershipChangeWorldTime = 0.0;     // shipping +0x168
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PossessionChangeAboveSpeed = 0.f; // 0x0180
	// shipping +0x178..+0x1A0: unidentified container with a non-trivial dtor (sub_140FBE2D0), reset via sub_140FDA4B0 on sleep.
	uint8 Pad_0174[0x30] = {};
	float LerpToRepDataRate = 10.f;            // shipping +0x1A4
	int32 SleepFramesThreshold = 100;          // shipping +0x1A8
	int32 SleepFrameCounter = 0;               // shipping +0x1AC
	int32 SyncMode = 0;                        // shipping +0x1B0 (0 = follow helper, 1 = attached to hand, 2 = lerp to rep data)
	uint8 Pad_01B4[0x4] = {};
	double TimeSinceHeld = 0.0;                // shipping +0x1B8
	double TimeSinceReleased = 0.0;            // shipping +0x1C0
	double ReleaseTimestamp = 0.0;             // shipping +0x1C8
	bool bSavedSimulatePhysics = false;        // shipping +0x1D0
	bool bSavedNotifyRigidBodyCollision = false; // shipping +0x1D1
	uint8 Pad_01D2[0x6] = {};
	UPROPERTY(BlueprintAssignable)
	FOnServerReclaimOwnership OnServerReclaimOwnership; // 0x0188
	UPROPERTY()
	TObjectPtr<AA2PhysicsSyncHelper> physicsSyncHelper; // 0x01D8
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> grabbableComp; // 0x0218
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxOverrideLocalOwnerPingSeconds = 0.f; // 0x0220
	float LocalOwnerPingOverride = -1.f;       // shipping +0x1E4 (world time of a local ownership claim)
	bool bUnknown1E8 = false;                  // shipping +0x1E8
	uint8 Pad_01E9[0xF] = {};
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> currentHand; // 0x0238
	UPROPERTY()
	FTransform CurrentOffset; // 0x0240
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> CurrentPawn; // 0x02A0
	UPROPERTY()
	TObjectPtr<AActor> currentOwner; // 0x02A8
	int32 LastHitsCount = 0;                   // shipping +0x208
	bool bLerpToHelper = false;                // shipping +0x20C
	uint8 Pad_020D[0x3] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LerpCorrectionMinDistanceThreshold = 0.f; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LerpCorrectionMaxDistanceThreshold = 0.f; // 0x02BC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float catchupRate = 0.f; // 0x02C0
	float SnapToHelperDistance = 5.f;          // shipping +0x21C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float maxExtrapolationTime = 0.f; // 0x02C8
	uint8 Pad_0224[0x4] = {};
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AA2PhysicsSyncHelper> physicsSyncHelperClass; // 0x02D0
	UPROPERTY(Instanced)
	TObjectPtr<UA2LODComponent> LODComponent; // 0x02D8

	UA2PhysicsSync();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	virtual void SetComponentTickEnabled(bool bEnabled) override;
	/** shipping 0x1454415e0[22284]: entering or leaving a ball rollback simulation (ABallSimManager). */
	void SetInBallSim(bool bInSim);
	/** shipping 0x145448600[22284]: claim local physics ownership (restores the saved collision flags on non-authority, stamps the claim time). */
	void ClaimLocalOwnership();

	// shipping 0x1454410f0[22284] (10 callers): writes the ownership part of PhysicsSyncRepData and marks it dirty.
	void SetOwnershipData(AActor* NewOwner, bool bIsHolding, bool bIsLeftHandHeld, double Timestamp);


protected:
	bool HasLocalAuthority() const;                         // shipping 0x145430a70[22284]
	FReplicatedPhysicsObjectData BuildLatestData() const;   // 0x145425040[22284]
	void ApplyServerData(const FReplicatedPhysicsObjectData& Data); // 0x145415b30[22284]
	/** 0x14546ad10 (0x1454137F0[22284]): LastOwnershipTimestamp = replicated timestamp; ForceNetUpdate on authority. */
	void RecordOwnershipTimestamp();
	/** CL 31419 0x145483c30 (non-reflected, name INFERRED): sends BuildLatestData (client: AVRPawn::Server_SendPhysicsPropData, else
	 *  ApplyServerData) unless the movement, transform, scale, radius and holding state still match PhysicsSyncRepData. */
	void SendDataIfChanged();
	/** CL 31419 0x145483f30 (non-reflected, name INFERRED): the server takes the prop back when its holder is gone. */
	void ReclaimServerOwnership();
	double LastPlayerHitTime = 0.0; // CL 31419 +0x1C0 (world time + 0.5 as float, stored as a double after a reported hit)
	/** CL 31419 +0x1B0 (non-reflected, name INFERRED): run on the server once the prop has been asleep for SleepTimeoutSeconds. */
	FSimpleDelegate OnSleepTimeoutNative;
	float SleepTimeoutSeconds = 90.f; // CL 31419 +0x1EC (ctor 0x145466160)
public:

	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsHeldByOtherActor(); // thunk 0x145329990
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsOwner(); // thunk 0x1453299c0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsOwningActor(); // thunk 0x1453299f0
	UFUNCTION()
	void OnRep_Data(); // thunk 0x145329a40
	UFUNCTION()
	void SendLatestData(); // thunk 0x145329aa0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ServerReclaimOwnership(); // thunk 0x145329ac0

	/** shipping +0x178: native multicast broadcast (0x140feb5b0) when the prop falls asleep in TickComponent. ADiscEntity::BeginPlay
	 *  binds a lambda (vtable 0x148659b20, ExecuteIfSafe 0x14536F150[22284]) that broadcasts the disc's OnGoToSleep. */
	FSimpleMulticastDelegate OnGoToSleepNative;
	/** shipping +0x198 (CL 31419, non-reflected; name INFERRED): pawns that use this disc as their local-only personal ball, maintained by
	 *  AVRPawn::SetLocalClientPersonalBall 0x1455c6490 (Contains 0x144529910, Remove 0x141101160, Add 0x1455994f0). */
	TSet<TObjectPtr<AVRPawn>> LocalPersonalBallPawns;
};

