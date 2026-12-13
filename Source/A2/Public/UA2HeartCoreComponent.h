// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "Engine/HitResult.h"
#include "InputCoreTypes.h"
#include "Engine/TimerHandle.h"
#include "UObject/NoExportTypes.h"
#include "UA2HeartCoreComponent.generated.h"

class AVRPawn;
class UA2AnimationSubsystem;
class UA2SoundComponent;
class UAkAudioEvent;
class UBallSpawnerComponent;
class UCurveFloat;
class UGrabComponent;
class UHapticFeedbackEffect_Base;
class URollbackGrabberRef;

// shipping size 0x580
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2HeartCoreComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Transient)
	TObjectPtr<URollbackGrabberRef> ActiveGrabber; // 0x0240
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DetectionDelay = 0.f; // 0x024C
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UBallSpawnerComponent> HeartBallSpawner; // 0x0258
	UPROPERTY(Transient)
	TObjectPtr<UA2AnimationSubsystem> AnimSys; // 0x0260
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> OwningPawn; // 0x0280
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> DisengageAudioEvent; // 0x0290
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ErrorAudioEvent; // 0x0298
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> InitialBuildupAudioEvent; // 0x02A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> OnGrabAudioEvent; // 0x02A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PullAudioEvent1; // 0x02B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PullAudioEvent2; // 0x02B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReadyLoopAudioEvent; // 0x02C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReadyPingAudioEvent; // 0x02C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ResetAudioEvent; // 0x02D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopAllAudioEvent; // 0x02D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float HandRadius = 0.f; // 0x02E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FName HeartBallSocket; // 0x02E4
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> InInner; // 0x02F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeHeightAngle = 0.f; // 0x0340
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeLength = 0.f; // 0x0344
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetDefault; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetLeanForward; // 0x0360
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetLeanSideways; // 0x0378
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LeanForwardAngle = 0.f; // 0x0390
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LeanSidewaysAngle = 0.f; // 0x0394
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OuterSphereOriginOffset; // 0x0398
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector InnerConeOriginOffset; // 0x03B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeWidthAngle = 0.f; // 0x03C8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> InOuter; // 0x03D0
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> OldInInner; // 0x0420
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> OldInOuter; // 0x0470
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> LeftGrabber; // 0x04C0
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool LeftHandAlignedToCore = false; // 0x04C8
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVector LeftHandLocation; // 0x04D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PalmAlignmentAngle = 0.f; // 0x04E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MinTouchDistance = 0.f; // 0x04EC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float OuterSphereRadius = 0.f; // 0x04F0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> RightGrabber; // 0x04F8
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool RightHandAlignedToCore = false; // 0x0500
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVector RightHandLocation; // 0x0508
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SpineLength = 0.f; // 0x0520
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2SoundComponent> SoundComponent; // 0x0528
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> CoreOnHaptic; // 0x0538
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> HeartbeatHaptic; // 0x0540
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> OnTouchHaptic; // 0x0548
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLogStateChanges = false; // 0x0550
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLogOverlapChanges = false; // 0x0551
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> PulseCurve; // 0x0558
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PulseScaleMaximum = 0.f; // 0x0560

	UFUNCTION()
	void OnBounceLocal(const FHitResult& ImpactResult, const FVector& ImpactVelocity); // thunk 0x14531db60
	UFUNCTION()
	void ReceiveGripAction(AVRPawn* GripOwner, URollbackGrabberRef* Grabber, bool ActionState); // thunk 0x14531e560
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetBall() const; // thunk 0x14531e830


	// Exclusion-volume helpers (non-reflected; caller AHeartBallExclusionVolume). Added by bin2 #5 (Theo-approved cross-owner request).
	void EnterExclusionVolume(); // shipping 0x145570f60
	void LeaveExclusionVolume(); // shipping 0x145568e90
	void SetExcluded(bool bNewExcluded); // shipping 0x145583540 (5 callers)
	bool bExcluded = false; // shipping +0x52C

	UA2HeartCoreComponent(); // ctor 0x14555e850 (dtor 0x14531cc50)
	virtual void BeginPlay() override; // slot 118, 0x145564070
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x145591080

	/** shipping 0x1454b0ab0[22284] (tail of AVRPawn::Client_GrabHeartBall 0x1454e2f60[22284]): the spawned heart ball goes into the active grabber's hand. */
	void HandleHeartBallSpawned(ADiscEntity* Ball);
	/** shipping 0x1454ba620[22284] (AVRPawn::Client_OnHeartBallReset 0x1454e3050[22284]): shows the chest proxy again and resets the spawned ball. */
	void HandleHeartBallReset();

protected:
	int32 ExclusionVolumeCount = 0; // shipping +0x528 (non-reflected; number of exclusion volumes the pawn is in; grip and reset only act when <= 0)

	void HandleCoreGrabbed(UGrabComponent* Grabber); // shipping 0x145573170 ("OnGrab - Activating")
	void HandleCoreReleased();                      // shipping 0x145572d60 ("OnDisengage - AVAILABLE")

	// Core state (+0x258): 0 available, 1 activating (grabbed, detection timer running), 2 active (pledged, pulsing), 3 pulled (ball spawned).
	enum : uint8 { StateAvailable = 0, StateActivating = 1, StateActive = 2, StatePulled = 3 };
	/** shipping 0x145581d90: sets the state (logs "State Change - %d -> %d" with bLogStateChanges). */
	void SetCoreState(uint8 NewState);
	/** shipping 0x145576340 ("OnPledge - ACTIVE"): the detection delay ran out while activating. */
	void HandleDetectionDelayElapsed();
	/** shipping 0x145576da0 ("OnPull - COMPLETE"): the hand left the outer volume while active: spawns the heart ball at the hand. */
	void HandleCorePulled();
	/** shipping 0x145574c00: a hand left the outer volume. */
	void HandleOuterVolumeEndOverlap(EControllerHand Hand);
	/** shipping 0x1455654d0: outer sphere / inner cone overlap tests of one hand; OutAligned = palm aligned to the core. */
	void UpdateHand(const FVector& HandLocation, EControllerHand Hand, const FVector& PalmNormal, bool& OutAligned);
	/** shipping 0x14556d350: the core frame, from the HeartBallSocket of the owner's animation instance, levelled to the pawn's up axis
	 *  and offset by the lean-blended origin offsets. */
	FTransform GetCoreTransform() const;
	/** shipping 0x14556cf10: world location of the grabber's hand socket (HandLSocket / HandRSocket). */
	FVector GetHandSocketLocation(const UGrabComponent* Grabber) const;
	/** shipping 0x1455715b0: sphere (Radius) against a cone (Tip, Axis, half angle AngleDegrees, Length) projected onto the plane of PlaneNormal. */
	static bool SphereOverlapsCone(const FVector& Center, float Radius, const FVector& Tip, const FVector& Axis, float AngleDegrees, float Length, const FVector& PlaneNormal);
	/** shipping 0x145571b50: angle between A and B (degrees) <= AngleDegrees. */
	static bool IsWithinAngle(const FVector& A, const FVector& B, float AngleDegrees);
	// timer callbacks (bound with CreateUObject in shipping's weak-object delegates)
	void PlayOnGrabAudio();           // 0x1454bc370[22284]
	void PlayInitialBuildupAudio();   // 0x1454bc340[22284]
	void StartPulse();                // 0x1454b9480[22284]
	void StartHeartbeat();            // 0x1454b9760[22284]
	void StopHandHaptic(EControllerHand Hand) const;

	int32 AttachedAnimationInstanceId = -1;   // +0x238 (animation instance the core is attached to; -1 until the renderer has one)
	float DetectionTimer = -1.f;              // +0x240
	uint8 CoreState = StateAvailable;         // +0x258
	bool bLeftCoreHapticPlaying = false;      // +0x259
	FTimerHandle StateTimerHandle;            // +0x260
	bool bRightCoreHapticPlaying = false;     // +0x268
	bool bAudioEngaged = false;               // +0x278
	bool bPulsing = false;                    // +0x54A
	float PulseStartTime = 0.f;               // +0x55C
	FVector PulseBaseScale = FVector::OneVector; // +0x560 (the proxy's relative scale when the core attached)
};
