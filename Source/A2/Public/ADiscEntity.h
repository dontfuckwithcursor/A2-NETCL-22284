// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UA2LODChild.h"
#include "UA2PoolingInterface.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "NetVarRef.h"
#include "ADiscEntity.generated.h"

class AActor;
class AModuleSlot;
class AVRPawn;
class UA2BallEntity;
class UA2CosmeticLoadout;
class UA2GravityComponent;
class UA2LODComponent;
class UA2PhysicsSync;
class UA2RollbackProp;
class UA2SoundComponent;
class UAkAudioEvent;
class UBallSpawnerComponent;
class UGrabComponent;
class UGrabbableComponent;
class UMaterial;
class UMaterialInstanceDynamic;
class UMaterialParameterCollection;
class UPropMovementComponent;
class USphereComponent;
class UStaticMeshComponent;

// shipping size 0x650
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API ADiscEntity : public AActor, public IImGuiDebuggable, public IA2LODChild, public IA2PoolingInterface
{
	GENERATED_BODY()
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FPlayerHitDelegate, ADiscEntity*, Disc, const FReplicatedPhysicsObjectData&, Data);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnBallGoToSleep);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldOverrideNetVarConfig = false; // 0x02D8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideBallHolderTerminalVelocity = 0.f; // 0x02DC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideMaxBrakeSpeedWhileHolding = 0.f; // 0x02E0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideMaxSpeedWhileHolding = 0.f; // 0x02E4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverridePushOffClampDeltaMulti = 0.f; // 0x02E8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideThrusterBeginStrengthWhileHolding = 0.f; // 0x02EC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldOverrideMaxSpeed = false; // 0x02F0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float OverrideMaxSpeed = 0.f; // 0x02F4
	UPROPERTY()
	float TimeLastUsedByPoolingManager = 0.f; // 0x02F8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float BasePushbackPercentage = 0.f; // 0x02FC
	UPROPERTY(BlueprintReadWrite, Category="A2")
	bool bHasBallBegunShrinking = false; // 0x0300
	UPROPERTY(BlueprintReadWrite, ReplicatedUsing=OnRep_IsFrozen, Category="A2")
	bool bIsFrozen = false; // 0x0301
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	bool bIsPersonalBall = false; // 0x0302
	UPROPERTY(BlueprintReadWrite, Replicated, Category="A2")
	bool bIsCTFBall = false; // 0x0303
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bShouldRaiseOnSleep = false; // 0x0304
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bOutlineVisible = false; // 0x0305
	UPROPERTY(BlueprintReadOnly, Category="A2")
	float CalculatedScale = 0.f; // 0x0308
	UPROPERTY(Replicated)
	FVector networkedReleasePosition; // 0x0310
	UPROPERTY()
	FOnBallGoToSleep OnGoToSleep; // 0x0328
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 RollbackRecentPlayerHit = 0; // 0x034C
	UPROPERTY(BlueprintReadOnly, Category="A2")
	double RollbackRecentPlayerHitTime = 0.0; // 0x0350
	UPROPERTY(BlueprintReadOnly, Category="A2")
	int32 RollbackPreviousPlayerHit = 0; // 0x0358
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_ModuleSlot, Category="A2")
	TObjectPtr<AModuleSlot> ModuleSlot; // 0x03A0
	UPROPERTY(BlueprintReadWrite, Transient, Instanced, Category="A2")
	TObjectPtr<UBallSpawnerComponent> Spawner; // 0x03A8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	int32 SpawnerIndex = 0; // 0x03B0
	int32 HeartballType = 0; // shipping +0x3B4 (non-reflected; SetHeartballType 0x1454161d0)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TEnumAsByte<EBallType> BallType; // 0x03B9
	UPROPERTY()
	int32 BallIndex = 0; // 0x03BC
	UPROPERTY(BlueprintReadWrite, Transient, Category="A2")
	TObjectPtr<UMaterialInstanceDynamic> grabBubbleMaterial; // 0x03E8
	UPROPERTY(ReplicatedUsing=OnRep_IsPooled)
	bool bIsPooled = false; // 0x03F5
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> lastPlayerToHoldThis; // 0x03F8
	UPROPERTY(Replicated)
	int32 networkedLastPlayerToHoldThis = 0; // 0x0430
	UPROPERTY(Replicated)
	int32 networkedPassCount = 0; // 0x0434
	UPROPERTY(Transient)
	TObjectPtr<AActor> owningActor; // 0x0438
	UPROPERTY()
	TObjectPtr<UMaterialParameterCollection> paramCollection; // 0x0440
	UPROPERTY(EditAnywhere, Category="A2")
	TObjectPtr<UMaterial> parentMaterial; // 0x0448
	UPROPERTY(Replicated, Transient)
	TArray<TObjectPtr<AVRPawn>> PawnsToIgnore; // 0x0458
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> playerHandHitAkAudioEvent; // 0x0468
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ballMovementSFXLoop; // 0x0478
	UPROPERTY(BlueprintAssignable)
	FPlayerHitDelegate PlayerHit; // 0x0480
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_PlayerWhoSpawnedThisBall, Transient, Category="A2")
	TObjectPtr<AVRPawn> PlayerWhoSpawnedThisBall; // 0x0490
	UPROPERTY(Transient)
	FReplayBall ReplayBall; // 0x04E0
	UPROPERTY()
	float StartingRadius = 0.f; // 0x0550
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UStaticMeshComponent> outlineComponent; // 0x0558
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Replicated, Instanced, Category="A2")
	TObjectPtr<UA2GravityComponent> gravityComponent; // 0x0560
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UPropMovementComponent> MovementComponent; // 0x0568
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> sphereComponent; // 0x0570
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2BallEntity> BallEntity; // 0x0578
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> ballSoundComponent; // 0x0580
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> NewGrabbableComponent; // 0x0588
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x0590
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PhysicsSync> physicsSync; // 0x0598
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2RollbackProp> RollbackProp; // 0x05A0
	UPROPERTY(BlueprintReadOnly, Replicated, Transient, Category="A2")
	bool bIsHeartBall = false; // 0x05BC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsTrailProperties VisualEffectsTrailProperties; // 0x05C0

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ballStolen(const FVector& ballLocation);
	UFUNCTION(Client, Reliable)
	void Client_SetVisibilityOfDiscComponents(bool newVisibility, AVRPawn* Pawn); // thunk 0x145369dd0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ClientUnreliablePlayerHit(const float AccelerationMagnitude);
	UFUNCTION()
	void ForceUpdate(); // thunk 0x145369ec0
	UFUNCTION(BlueprintCallable, Category="A2")
	void Freeze(bool hideOutline, bool freezeGrabbable); // thunk 0x145369ee0
	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout() const; // thunk 0x14536a050
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetDiscBounces(); // thunk 0x14536a080
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetDiscPasses(); // thunk 0x14536a0b0
	UFUNCTION()
	FVector GetDiscPosition() const; // thunk 0x1435191c0
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetDiscVelocity(); // thunk 0x14536a0d0
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetForwardVectorLuau(); // thunk 0x1435150d0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void GetGameSoundManagerEvent(FName SlotID);
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetGravityDirection(); // thunk 0x14536a110
	UFUNCTION(BlueprintCallable, Category="A2")
	FVector GetLastGravityDirection(); // thunk 0x14536a160
	UFUNCTION(BlueprintPure, Category="A2")
	AVRPawn* GetPlayerWhoSpawnedThisBall() const; // thunk 0x14536a1b0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetTrailVisibility() const; // thunk 0x14536a1d0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void interceptionEvent(int32 teamIndex, const FString& newSlotID);
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsPooled(); // thunk 0x14536a650
	UFUNCTION(NetMulticast, Unreliable)
	void Multicast_UnreliablePlayerHit(const float AccelerationMagnitude); // thunk 0x142dfab40
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void NewHitEvent(const FReplicatedPhysicsObjectData& Data, bool bIsLeftHand);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnBackInPool();
	UFUNCTION()
	void OnGrabbedCallback(UGrabComponent* grabComponent); // thunk 0x14536a780
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnOutOfPool();
	UFUNCTION()
	void OnReleasedCallback(UGrabComponent* grabComponent); // thunk 0x14536a810
	UFUNCTION()
	void OnRep_IsFrozen(); // thunk 0x14536a8a0
	UFUNCTION()
	void OnRep_IsPooled(); // thunk 0x14536a8c0
	UFUNCTION()
	void OnRep_ModuleSlot(); // thunk 0x14536a8e0
	UFUNCTION()
	void OnRep_PlayerWhoSpawnedThisBall(); // thunk 0x14536a900
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PassEventServer(int32 teamIndex, int32 passCount);
	UFUNCTION()
	void PlayerHitOnServerLuau(ADiscEntity* Disc, const FReplicatedPhysicsObjectData& Data, bool bIsLeftHand); // thunk 0x14536a920
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void PlayerWhoSpawnedThisBallEvent_Blueprint();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ResetHeartBall();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ResetMainBodyColor();
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_SetVelocity(const FVector& vel); // thunk 0x14536af30
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ServerDiscGrabbed();
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ServerDiscReleased();
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAngularVelocity(const FVector& vel); // thunk 0x14536afc0
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void SetEnableHUDIndicator(bool Enable);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetEnableHUDIndicator2(bool Enable); // thunk 0x14536ba70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHeartballType(int32 NewType); // thunk 0x14536bb00
	UFUNCTION()
	void SetIgnorePawn(AVRPawn* Actor, bool bShouldIgnore); // thunk 0x14536bb90
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void SetMainBodyColor(const FLinearColor& Color);
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOwnerServer(); // thunk 0x14536bf30
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerWhoSpawnedThisBall(AVRPawn* InPlayerWhoSpawnedThisBall); // thunk 0x14536bf50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRadius(float NewRadius); // thunk 0x14536bfe0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetTrailVisibility(const bool bVisible) const; // thunk 0x14536c5c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVelocity(const FVector& vel); // thunk 0x14536c650
	UFUNCTION()
	void SetVisibilityOfDiscComponents(bool newVisibility); // thunk 0x14536c6e0
	UFUNCTION()
	void TakeOwnershipOfPersonalBall(); // thunk 0x14536c790
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ToggleSphereMeshBatching(bool bNewShouldBatch);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UnFreeze(bool reenableSimulation); // thunk 0x14536c7d0

	ADiscEntity();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override;
	// IA2PoolingInterface (sub-vtable 0x1485c7108 at +0x2D0; names INFERRED)
	virtual void OnPoolObjectCreated() override;                                                     // slot 2, 0x145401ec0
	virtual void OnPoolObjectRequested(const FVector& Location, const FRotator& Rotation) override; // slot 3, 0x145407a00
	virtual void OnPoolObjectReturned() override;                                                    // slot 4, 0x145407b10

	// shipping 0x14536b1f0[22284] (no UFUNCTION): stops the movement simulation (inverse of ForceUpdate); hides a heart ball.
	void DisableSimulation();

	// shipping 0x145370be0[22284]: physicsSync reports an owning actor that is currently holding the disc.
	bool IsBeingHeld() const;
	// shipping 0x1453fa860: RollbackRecentPlayerHit if set, else the holding AVRPawn's PlayerIndex, else -1.
	int32 GetLastHitPlayerID() const;
	// shipping 0x1454163c0: sets bIsPooled (push model) and applies the OnRep_IsPooled logic locally.
	void SetIsPooled(bool bNewIsPooled);
	// shipping 0x145379f70[22284]: ballSoundComponent->Stop().
	void StopBallSound();
	// shipping 0x145368b90[22284]: calls AOneillGravityActor::OnEnterGravityVolume(this) on every AOneillGravityActor in the world.
	void EnterAllOneillGravityVolumes();
	// CL 31419 0x1454089e0 (name from its log text): sleep-timeout handler bound to physicsSync->OnSleepTimeoutNative in BeginPlay.
	void OnSleepDestroy();

	// shipping 0x145373ae0[22284] (UA2ReplaySystem::TickRecording record filter; name inferred): IsValid(this), MovementComponent set,
	// not hidden, not pooled.
	bool ShouldRecordInReplay() const;
	// shipping 0x145371030[22284] (UA2ReplaySystem::TickRecording ball fill; name inferred): rebuilds ReplayBall (+0x450) and copies it out.
	void FillReplayBall(FReplayBall& OutBall);

	// Non-reflected members (shipping offsets)
	FDelegateHandle PhysicsSyncDelegateHandle; // shipping +0x308 (bound on physicsSync's native multicast at +0x178)
	int32 BallLocationIndex = 0; // shipping +0x378 (slot in MPC_GlobalBallData)
	FName BallLocationParamName; // shipping +0x37C ("BallLocation<N>")
	float SleepTimeBeforeReset = 90.f; // shipping +0x384 (ctor 0x1453e0680: 90.0f) (personal/heart ball is reset after physicsSync->SleepTimer exceeds this)
	// shipping +0x388..+0x3A8: config.ballSettings subscription handle (BeginPlay, subscribe helper 0x145358c30[22284]; EndPlay releases it)
	FNetVarSubscriptionHandle BallSettingsSubscription;
	// shipping 0x145375a80[22284]: copies the config.ballSettings values into the grab overrides and MovementComponent (MaxSpeed, GlobalGravityScale).
	void OnBallSettingsChanged();
	int32 LastFrozenTime = 0; // shipping +0x444 ((int)World->TimeSeconds when frozen)
	// shipping +0x4F8..+0x508: pawn tuning overrides applied to the holder on grab (values passed to AVRPawn setters)
	float LastHitWorldTime = 0.f;  // shipping +0x314 (UA2PhysicsSync::OnRep_Data 0x14547ee60 raises it to the world time on new hits)
	float LastHandHitSoundTime = 0.f; // shipping +0x3F0 (PlayHandHitSound 0x14540c630: at most one RTPC update per 0.5 s)
	/** shipping 0x14540c630: hand-hit sound from the ball sim contact solver (RTPC_Ball_Hand_Hit_Volume, then playerHandHitAkAudioEvent). */
	void PlayHandHitSound(float Volume);
	bool bBallSpeedRTPCAtRest = false; // shipping +0x3B8 (UpdateBallSpeedRTPC sends the zero speed once)
	/** CL 31419 0x1454207c0 (name INFERRED; ball sim, clients): RTPC_Ball_Speed = the movement speed, or 0 once (at rest or not simulating). */
	void UpdateBallSpeedRTPC();
	float GrabOverride4F8 = -1.f;  // shipping +0x4F8 -> AVRPawn +0xBF8 setter (0x1455c6830)
	float GrabOverride4FC = 100.f; // shipping +0x4FC -> AVRPawn +0x9EC setter (0x1455c4bf0)
	float GrabOverride500 = 100.f; // shipping +0x500 -> AVRPawn +0xD78 setter (0x1455c6570)
	float GrabOverride504 = 1.f;   // shipping +0x504 -> AVRPawn +0xAC0 setter (0x1455c67f0)
	float GrabOverride508 = 250.f; // shipping +0x508 -> AVRPawn +0x9B0 setter (0x1455c6850)
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateBallSettings(const FBallSettings& NewSettings); // thunk 0x14536c860
};
