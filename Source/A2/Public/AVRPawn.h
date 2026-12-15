// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ToolBase.h"
#include "AAItemsTypes.h"
#include "AAProgressionTypes.h"
#include "Engine/HitResult.h"
#include "Engine/NetSerialization.h"
#include "Engine/TimerHandle.h"
#include "GameFramework/Pawn.h"
#include "GameplayTagContainer.h"
#include "InputCoreTypes.h"
#include "Layout/WidgetPath.h"
#include "UImGuiDebuggable.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "NetVarRef.h"
#include "AVRPawn.generated.h"

class AA2FreezeVolume;
class AA2RollbackManager;
class AA2ToolBase;
class AA2WieldableToolBase;
class AActor;
class ABallSimManager;
class ACTFBall;
class AController;
class ADiscEntity;
class AModuleSlot;
class APartyBoxActor;
class APawn;
class APlayerController;
class APlayerRenderer;
class AVRPlayerController;
class UA2CTFParticipantComponent;
class UA2GravityComponent;
class UA2HapticsComponent;
class UA2HeartCoreComponent;
class UA2LODComponent;
class UA2OutOfBoundsComponent;
class UA2PawnNetInputComponent;
class UA2PlayerEntity;
class UA2PlayerModerationComponent;
class UA2PlayerQuestComponent;
class UA2PlayerTeamComponent;
class UA2PledgeCoreComponent;
class UA2PreventQuestCheatingComponent;
class UA2RollbackPlayer;
class UA2SoundComponent;
class UA2ToolSpawnerComponent;
class UAkAudioEvent;
class UAkRtpc;
class UAxHeadlessClientController;
class UAxMothershipTransactionComponent;
class UBallSpawnerComponent;
class UBasicBoostComponent;
class UBoxComponent;
class UCurveFloat;
class UDamageType;
class UGrabComponent;
class UGrabbableComponent;
class UGrabbableSocketComponent;
class UHapticFeedbackEffect_Base;
class ULocalPawnUtilitiesComponent;
class ULuauVM;
class UMetaXRHapticClip;
class UNetEventsBridge;
class UNetVarsBridge;
class UObject;
class UPhysicalMaterial;
class UPrimitiveComponent;
class URollbackGrabberRef;
class USceneComponent;
class USoundBase;
class USphereComponent;
class UStaticMeshComponent;
class UWidgetInteractionComponent;
class UWorld;
class UA2PhysicsSync;

/** Non-reflected size-limited float sample history used by AVRPawn (shipping layout {int32 MaxSamples; TArray<float> Samples}). */
struct FA2PawnFloatSampleHistory
{
	int32 MaxSamples = 0;
	TArray<float> Samples;
};
/**
 * Non-reflected per-hand contact state (shipping 0x280 bytes per hand at AVRPawn +0x1288 (left) / +0x1508 (right);
 * AVRPawn::HandContacts[2], index 0 = left). Reset by ResetHandCollisions (0x145501900[22284]). Written by UpdateHandContact
 * 0x1454EEA60[22284] (Hit/bColliding/PreviousHit/slide flags), UpdateHandContactState 0x14550C020[22284] and loop 1 of 0x1454F7FC0[22284].
 * Offsets binary-verified (handoffs\native_struct_layouts.md); static_asserts in AVRPawn.cpp (Game layout).
 */
struct FA2PawnHandContactState
{
	FHitResult Hit;                          // +0x000
	FHitResult PreviousHit;                  // +0x0F8 (the hand sweep's secondary hit: 0x1454EEA60[22284] stores its 3rd argument here)
	bool bColliding = false;                 // +0x1F0 (Hit.Time < 1; -> FReplicatedFrequentData left/rightColliding)
	bool bSliding = false;                   // +0x1F1 (-> left/rightSliding)
	bool bSlidePaddling = false;             // +0x1F2 (-> left/rightSlidePaddling when bColliding)
	bool bCarving = false;                   // +0x1F3 (passed to the renderer's carving RTPC setter 0x1454d5890)
	float CarvingTurnForce = 0.f;            // +0x1F4 (passed to 0x1454d5890)
	double Qword1F8 = 0.0;                   // +0x1F8 (World->TimeSeconds when carving started; 0x14550C020[22284])
	uint8 Pad200[0x8] = {};                  // +0x200 (not read by any reconstructed function)
	FVector GrabResetVector = FVector::ZeroVector; // +0x208 (was AVRPawn::Left/RightGrabResetVector +0x1490/+0x1710)
	bool bGrabResetPending = false;          // +0x220 (was AVRPawn::bLeft/bRightGrabResetPending +0x14A8/+0x1728)
	uint8 Pad221[0x7] = {};                  // +0x221
	FVector Vector228 = FVector::ZeroVector; // +0x228 (hand sweep velocity (HandTarget - collision location) / dt; loop 1 of 0x1454F7FC0[22284])
	float ContactTime = 0.f;                 // +0x240 (was Int240; loop 3 of 0x1454F7FC0[22284] adds dt while colliding, zeroes it when free)
	uint8 Pad244[0x4] = {};                  // +0x244
	FVector LastFreeHandLocation = FVector::ZeroVector; // +0x248 (loop 3: GetHandCollisionTransform(Hand, false) translation while not colliding)
	FVector Vector260 = FVector::ZeroVector; // +0x260
	float Float278 = 0.f;                    // +0x278 (sliding friction strength; loop-3 solver of 0x1454F7FC0[22284]; slide brake when bSliding && > 5000)
	float HapticCorrectionSpeed = 0.f;       // +0x27C (was Pad27C; 0x1454FC780[22284] averages the hand correction speed with this previous raw value)
};
/**
 * Non-reflected per-hand auxiliary state (shipping 0x98 bytes per hand at AVRPawn +0x18D0 (left) / +0x1968 (right);
 * AVRPawn::HandAux[2], index 0 = left). FloatHistory (+0x58) was AVRPawn::FloatHistoryA/B (+0x1928/+0x19C0).
 */
struct FA2PawnHandAuxState
{
	bool Byte00 = false;                     // +0x00
	uint8 Pad01[0x27] = {};                  // +0x01
	uint64 Qword28 = 0;                      // +0x28
	uint64 Qword30 = 0;                      // +0x30
	int32 Int38 = 0;                         // +0x38
	uint8 Pad3C[0x4] = {};                   // +0x3C
	uint64 Qword40 = 0;                      // +0x40
	uint64 Qword48 = 0;                      // +0x48
	uint64 Qword50 = 0;                      // +0x50
	FA2PawnFloatSampleHistory FloatHistory;  // +0x58 (BeginPlay refills with 7 zeros)
	int32 Int70 = 0;                         // +0x70
	uint8 Pad74[0x4] = {};                   // +0x74
	FVector Vector78 = FVector::ZeroVector;  // +0x78
	bool Byte90 = false;                     // +0x90
	uint8 Pad91[0x7] = {};                   // +0x91
};
/**
 * Non-reflected per-hand surface tuning (shipping 0x24 bytes per hand at AVRPawn +0x1AE8 (left) / +0x1B0C (right)),
 * rebuilt every hand-collision update by BuildHandSurfaceStates 0x14550C530[22284] from UA2Config values, grip and grab state.
 */
struct FA2PawnHandSurfaceState
{
	bool bEasyPaddleSpeedGain = false;       // +0x00 (*CfgEnableEasyPaddleSpeedGain; push-off gate, paddle factor 0.3 instead of 0.4)
	float NoSlideImpactAngle = 0.f;          // +0x04 (degrees; *CfgHandsNoSlideImpactAngle, 45 with grab friction)
	float FrictionStrength = 0.f;            // +0x08 (*CfgSlidingFrictionStrength, 6600 with grab friction)
	bool Byte0C = false;                     // +0x0C
	bool Byte0D = false;                     // +0x0D
	bool Byte0E = false;                     // +0x0E (blocks the paddle-release push-off)
	float MinVelForSlide = 0.f;              // +0x10 (*CfgMinVelForSlide)
	bool bGrabFriction = false;              // +0x14
	bool bMagnetHand = false;                // +0x15 (grip held, grabber empty, *CfgEnableMagnetHands)
	float Float18 = 1.f;                     // +0x18 (0.5 with the palm collision offset; < 1 enables push-off)
	float Float1C = 1.f;                     // +0x1C
	bool bPalmCollision = false;             // +0x20 (*CfgEnablePalmCollisionOffset or 0x149C5D260[22284])
	bool Byte21 = true;                      // +0x21
};
/**
 * Non-reflected per-hand state of the MANUAL_HAND_PUSH reorientation (shipping 0x20 bytes per hand at AVRPawn +0x1CC0 (left) / +0x1CE0
 * (right); AVRPawn::HandReorientStates[2]). Read and written only by 0x1455559d0 (UpdateRotation). Ctor 0x1454d9095[22284]..: 0 / ZeroVector.
 */
struct FA2PawnHandReorientState
{
	float LingerTimer = 0.f;                              // +0x00 (reset to FHandReorientationParams::LingerTime while the hand pushes)
	FVector PreviousHandDirection = FVector::ZeroVector;  // +0x08 (normalized State hand location of the previous update)
};
/**
 * Non-reflected 0x40-byte velocity sampler ring (AVRPawn +0x720 / +0x760 and 6 more). Member defaults = the AVRPawn ctor's
 * inline stores (0x1454d7bee[22284]..), Init 0x145570f80, writer AddSample 0x145595060, reader GetAverage 0x14556c490.
 */
struct FA2PawnVelocitySample
{
	FVector Value = FVector::ZeroVector;     // +0x00 (velocity: position delta / dt)
	float Time = 0.f;                        // +0x18
	float DeltaTime = 0.f;                   // +0x1C
};
struct FA2PawnVelocitySampler
{
	int32 Head = 0;                          // +0x00 (ring index of the next write)
	uint8 Pad04[0x4] = {};                   // +0x04
	int64 LastFrame = -1;                    // +0x08 (GFrameCounter of the last AddSample)
	FVector LastPosition = FVector::ZeroVector; // +0x10
	float CurrentTime = -1.f;                // +0x28
	int32 Count = 10;                        // +0x2C (ring capacity)
	TArray<FA2PawnVelocitySample> Samples;   // +0x30

	/** shipping 0x145570f80: Count = InCount; LastPosition = 0; Samples = InCount x {0, Time -1, DeltaTime 1/90}. */
	void Init(int32 InCount);
	/** shipping 0x145595060: records (Position - LastPosition) / DeltaSeconds; a second call in the same frame adds to the last sample. */
	void AddSample(float DeltaSeconds, float Time, const FVector& Position);
	/** shipping 0x14556c490: average of the samples newer than CurrentTime - Window (zero when none). */
	FVector GetAverage(float Window) const;
	/** shipping 0x1454AF330[22284] (5 callers, name inferred): the newest sample's value (ring index Head - 1, wrapping to Count - 1). */
	FVector GetLatest() const;
	/** shipping 0x1454AC0E0[22284]: time-weighted average over the last Window seconds (the ball sim inputs use 1/45 s). */
	FVector GetTimeWeightedAverage(float Window) const;
};
// shipping size 0x1E60
UCLASS(Blueprintable, BlueprintType, Config=Game)
class A2_API AVRPawn : public APawn, public ILuauPlugin, public IImGuiDebuggable
{
	GENERATED_BODY()
	friend class ACTFBall; // CL 31419 flag planting (0x145439660 / 0x14544faa0) reads GetFragmentHeadTransWorld (0x1455b1790)
	friend class AA2TowBot; // CL 31419 TickMatchPlayer (0x145490ff0) reads GetFragmentHeadTransWorld (0x1455b1790) and PawnVelocity (0x1455b3bd0)
	friend class ABallSimManager; // ball sim frame step (ABallSimManagerSimulate.cpp) reads and writes the movement / ownership state
	friend class UA2OutOfBoundsComponent; // HandleOutOfBoundsRecovery (0x145485fe0) uses GetFragmentHeadTransWorld (0x1454EA210[22284])
	friend class UA2PlayerTeamComponent; // CL 31419 team logic (0x1453d1310 / 0x1453c72b0 / 0x1453c74d0) reads GetTeamIndexInternal and the cosmetics fragment
	friend class UA2ToolSpawnerComponent; // the tick helper 0x1454a3730[22284] reads the fragment hand transforms (0x1455b1db0 / 0x1455b3570)
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnSettingsAndSafetyUpdated, const FA2SettingsAndSafety&, NewSettingsAndSafety);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FA2OnServerOnlySettingsAndSafetyUpdated, const TArray<FA2SettingsAndSafetyPlayerEntry>&, NewClientVersionOfServerOnlySettingsAndSafety);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnCosmeticUpdateDelegate);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FDelegateTriggerAction, AVRPawn*, OwnerPawn, UGrabComponent*, Grabber, bool, ActionState, EControllerHand, Hand);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateGripAction, AVRPawn*, OwnerPawn, URollbackGrabberRef*, Grabber, bool, ActionState);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FSoundEvent, bool, isLeftHand);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FInitialPlayerEnteredArenaDelegate, const FString&, SlotID);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateBeforeDestroy, AVRPawn*, Pawn);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLastPlayerLeftArenaDelegate, const FString&, SlotID);
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<USoundBase> AlarmSound; // 0x0350
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ErrorSound; // 0x0358
	UPROPERTY()
	bool bHasAlreadyBeenTeleportedToOverriddenSpawn = false; // 0x0360
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2HapticsComponent> HapticsPlayer; // 0x06A8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool LeftUITouchingBufferEnabled = false; // 0x06B0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool LeftUITouchingBufferClickOnRelease = false; // 0x06B1
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LeftUITouchingBufferMaxDistanceOut = 0.f; // 0x06B4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float LeftUITouchingBufferMaxDistanceIn = 0.f; // 0x06B8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector LeftUITouchingPlaneNormal; // 0x06C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector LeftUITouchingPlanePoint; // 0x06D8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool RightUITouchingBufferEnabled = false; // 0x0710
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool RightUITouchingBufferClickOnRelease = false; // 0x0711
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RightUITouchingBufferMaxDistanceOut = 0.f; // 0x0714
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float RightUITouchingBufferMaxDistanceIn = 0.f; // 0x0718
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RightUITouchingPlaneNormal; // 0x0720
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FVector RightUITouchingPlanePoint; // 0x0738
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bTouchUIClickOnOverlap = false; // 0x0770
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float TouchUIBufferCancelDistance = 0.f; // 0x0774
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TouchUISoundOnPress; // 0x0778
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TouchUISoundOnRelease; // 0x0780
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> TouchUISoundOnClick; // 0x0788
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> TouchUIHapticOnPress; // 0x0790
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> TouchUIHapticOnRelease; // 0x0798
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> TouchUIHapticOnClick; // 0x07A0
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMetaXRHapticClip> TouchUIHapticOnEmptyRelease; // 0x07A8
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2RollbackPlayer> RollbackPlayerComponent; // 0x07B0
	UPROPERTY()
	bool bWasRInteractorOnWidget = false; // 0x09B8
	UPROPERTY()
	bool bWasLInteractorOnWidget = false; // 0x09B9
	UPROPERTY()
	bool bEnableTouchUI = false; // 0x09BA
	UPROPERTY()
	int32 WidgetInteractionActiveCounter = 0; // 0x09BC
	UPROPERTY()
	FTimerHandle TouchUIDoubleClickDelayTimerL; // 0x09C0
	UPROPERTY()
	FTimerHandle TouchUIDoubleClickDelayTimerR; // 0x09C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerSlideRechargeLoop; // 0x09D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerSlideRechargeLoop; // 0x09D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TEnumAsByte<ERotationMode> defaultRotationMode; // 0x09F8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TEnumAsByte<ERotationMode> rotationMode; // 0x09F9
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SmoothQuatTurnSpeed = 0.f; // 0x09FC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float ReorientTurnSpeedDampener = 0.f; // 0x0A00
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	float manualReorientScale = 0.f; // 0x0A04
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float smoothReorientationSpeed = 0.f; // 0x0A08
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FHandReorientationParams HandReorientationParams; // 0x0A0C
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool bInTransitionZone = false; // 0x0A28
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool enableHandCollision = false; // 0x0A40
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffGainedSpeedCurve; // 0x0A78
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UCurveFloat> clampPushOffBaseSpeedCurve; // 0x0A80
	UPROPERTY()
	TObjectPtr<UCurveFloat> PushOffSpeedCurve; // 0x0B48
	UPROPERTY()
	double timeBeganClimbing = 0.0; // 0x0B58
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> hapticGeneric; // 0x0B88
	UPROPERTY()
	TObjectPtr<AVRPawn> lastMomentumTransferPlayer; // 0x0C68
	UPROPERTY()
	FSafeMoveUtil safeMoveUtil; // 0x0D90
	UPROPERTY()
	FSafeMoveUtil leftHandMoveUtil; // 0x0DA8
	UPROPERTY()
	FSafeMoveUtil rightHandMoveUtil; // 0x0DC0
	UPROPERTY()
	FReplicatedFrequentData LocalFreqData; // 0x0DD8
	UPROPERTY()
	FReplicatedClimbingData LocalClimbData; // 0x0E78
	UPROPERTY(Transient)
	TObjectPtr<AActor> leftGrabbedActor; // 0x0EA0
	UPROPERTY(Transient)
	TObjectPtr<AActor> rightGrabbedActor; // 0x0EA8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> playSFXGripBrokenEvent; // 0x0EE0
	UPROPERTY()
	TArray<TObjectPtr<AVRPawn>> playersToPredict; // 0x0F10
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UCurveFloat> regrabPushoffSpeedCurve; // 0x0F20
	UPROPERTY(Instanced)
	TObjectPtr<UGrabComponent> CurrentClimber; // 0x0F30
	UPROPERTY()
	bool bCanGrabOtherPawns = false; // 0x0F38
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateBeforeDestroy OnBeforeDestroy; // 0x0F48
	UPROPERTY(BlueprintAssignable, Category="A2")
	FInitialPlayerEnteredArenaDelegate InitialPlayerEnteredArena; // 0x0F58
	UPROPERTY(BlueprintAssignable, Category="A2")
	FInitialPlayerEnteredArenaDelegate LastPlayerLeftArena; // 0x0F68
	UPROPERTY()
	TObjectPtr<ABallSimManager> BallSimManager; // 0x1658
	UPROPERTY()
	TObjectPtr<AA2RollbackManager> RollbackManager; // 0x1660
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PawnNetInputComponent> NetInputComponent; // 0x1668
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<AActor> discInteractionDebugClass; // 0x16A8
	UPROPERTY(BlueprintAssignable, Category="A2")
	FSoundEvent gripBroken; // 0x16C0
	UPROPERTY(VisibleAnywhere, Category="A2")
	FDelegateGripAction OnGripAction; // 0x16D0
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateTriggerAction OnTriggerAction; // 0x16E0
	UPROPERTY(Instanced)
	TObjectPtr<UBallSpawnerComponent> PersonalBallSpawner; // 0x16F0
	UPROPERTY()
	bool bQueuedToUpdateRotationMode = false; // 0x16F8
	UPROPERTY()
	bool bQueuedToEnableHandCollision = false; // 0x16F9
	UPROPERTY()
	TEnumAsByte<ERotationMode> QueuedRotationMode; // 0x16FA
	UPROPERTY(BlueprintReadOnly, Replicated, Category="A2")
	uint8 PlayerIndex = 0; // 0x16FB
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Replicated, Category="A2")
	TObjectPtr<APlayerController> OwningController; // 0x1700
	UPROPERTY()
	TObjectPtr<AVRPlayerController> vrController; // 0x1708
	UPROPERTY(ReplicatedUsing=OnRep_CurrentRollbackSimulationOutline)
	FRollbackSimulationOutline CurrentRollbackSimulationOutline; // 0x1710
	uint8 Pad1738[0x18] = {}; // +0x1738 non-reflected, not decoded
	bool bSuppressLeftHandHaptics = false;  // +0x1750 non-reflected (name INFERRED): SetHandHapticsByValue skips the left hand while set
	bool bSuppressRightHandHaptics = false; // +0x1751 non-reflected (name INFERRED)
	bool Bool1752 = false; // +0x1752 non-reflected (name unknown): FA2RollbackPaddleMovement::Simulate keeps both push-off timers running while set
	UPROPERTY()
	TMap<TObjectPtr<USphereComponent>, FPawnHandOverlaps> PreviousFrameHandOverlaps; // 0x1758
	UPROPERTY()
	TMap<TObjectPtr<USphereComponent>, FPawnHandOverlaps> ActiveHandOverlaps; // 0x17A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TSubclassOf<ADiscEntity> TestBallType; // 0x1860
	UPROPERTY()
	TObjectPtr<UAxHeadlessClientController> HeadlessClientController; // 0x1868
	UPROPERTY(BlueprintAssignable)
	FA2OnRefreshOnlineInventoryComplete OnRefreshOnlineInventoryComplete; // 0x1870
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryChanged OnChanged; // 0x1880
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryItemAdded OnItemAdded; // 0x1890
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryItemChanged OnItemChanged; // 0x18A0
	UPROPERTY(BlueprintAssignable)
	FA2OnInventoryItemRemoved OnItemRemoved; // 0x18B0
	UPROPERTY()
	FA2ItemCatalog ItemCatalog; // 0x18C0
	UPROPERTY()
	FA2ItemSlots ItemSlots; // 0x1910
	UPROPERTY()
	TObjectPtr<ADiscEntity> currentDiscEntity; // 0x1940
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBasicBoostComponent> BoostComponent; // 0x1948
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PreventQuestCheatingComponent> PreventQuestCheatingComponent; // 0x1950
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> rootCollision; // 0x1958
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> headLocal; // 0x1960
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> LeftHandLocal; // 0x1968
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> RightHandLocal; // 0x1970
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> rightHandCollision; // 0x1978
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> leftHandCollision; // 0x1980
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RightUICollision; // 0x1988
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> LeftUICollision; // 0x1990
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> RightUIHoverCollision; // 0x1998
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USphereComponent> LeftUIHoverCollision; // 0x19A0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetInteractionComponent> WidgetInteractionComponentL; // 0x19A8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetInteractionComponent> WidgetInteractionComponentR; // 0x19B0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> regrabHeadCollision2; // 0x19B8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> regrabGrabbableComponent; // 0x19C0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> regrabBodyCollision; // 0x19C8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> regrabBodyGrabbableComponent; // 0x19D0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBoxComponent> regrabShoulderCollision; // 0x19D8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabbableComponent> regrabShoulderGrabbableComponent; // 0x19E0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> LeftGrabber; // 0x19E8
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> RightGrabber; // 0x19F0
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UBallSpawnerComponent> heartBallSpawner; // 0x19F8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2HeartCoreComponent> HeartCoreComponent; // 0x1A00
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> HeartCoreSoundComponent; // 0x1A08
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PledgeCoreComponent> LeftToolPledgeCoreComponent; // 0x1A10
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PledgeCoreComponent> RightToolPledgeCoreComponent; // 0x1A18
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2GravityComponent> GravityComponent; // 0x1A20
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerTeamComponent> TeamComponent; // 0x1A28
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerEntity> entity; // 0x1A30
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2OutOfBoundsComponent> OutOfBoundsComponent; // 0x1A38
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetInteractionComponent> WidgetInteractionComponent; // 0x1A40
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> InteractionCursorRoot; // 0x1A48
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x1A50
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> LeftHandRechargeSoundAK; // 0x1A58
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> RightHandRechargeSoundAK; // 0x1A60
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2PlayerQuestComponent> PlayerQuestComponent; // 0x1A68
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UNetVarsBridge> netVarsBridge; // 0x1A70
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UNetEventsBridge> netEventsBridge; // 0x1A78
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2ToolSpawnerComponent> ToolSpawnerComponent; // 0x1A80
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2WieldableToolBase> LeftHandWieldableBehavior; // 0x1A88
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AA2WieldableToolBase> RightHandWieldableBehavior; // 0x1A90
	UPROPERTY(BlueprintReadWrite, Category="A2")
	TEnumAsByte<EPlayerHand> PreferredHand; // 0x1A98
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2CTFParticipantComponent> CTFParticipant; // 0x1AA0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2PlayerModerationComponent> PlayerModerationComponent; // 0x1AA8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UAxMothershipTransactionComponent> MothershipTransactionComponent; // 0x1AB0
	UPROPERTY(BlueprintReadOnly, Transient, Category="A2")
	FCosmeticDataOutsideInventorySystem CosmeticDataOutsideInventorySystem; // 0x1AB8
	UPROPERTY(BlueprintAssignable)
	FA2OnCosmeticUpdateDelegate OnClientCosmeticsCustomizationUpdated; // 0x1AC8
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EA2ItemSlot LeftHandItemHomeSlot; // 0x1AF1
	UPROPERTY(BlueprintReadWrite, Category="A2")
	EA2ItemSlot RightHandItemHomeSlot; // 0x1AF2
	/** shipping +0x1AF8 / +0x1B00 (non-reflected, name INFERRED): per hand (index 1 = right), the 1 s timer that ends the grip-swap cooldown. */
	FTimerHandle GripSwapCooldownTimers[2];
	/** shipping +0x1B08 / +0x1B09 (non-reflected, name INFERRED): per hand, set by a grip swap and cleared by its timer. */
	bool bGripSwapCooldown[2] = {};
	UPROPERTY(ReplicatedUsing=OnRep_Freezing)
	bool bFreezing = false; // 0x1B18
	UPROPERTY(ReplicatedUsing=OnRep_Health)
	float Health = 0.f; // 0x1B1C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaximumHealth = 0.f; // 0x1B20
	UPROPERTY(Transient)
	TSet<TObjectPtr<AA2FreezeVolume>> OverlappingFreezeVolumes; // 0x1B28
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartFreezeLoop; // 0x1B78
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopFreezeLoop; // 0x1B80
	UPROPERTY(Transient, Instanced)
	TObjectPtr<ULocalPawnUtilitiesComponent> LocalPawnUtilitiesComponent; // 0x1B88
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TSubclassOf<ULocalPawnUtilitiesComponent> LocalPawnUtilitiesComponentClass; // 0x1B90
	UPROPERTY(Transient)
	TObjectPtr<ADiscEntity> HeartBall; // 0x1B98
	UPROPERTY(ReplicatedUsing=OnRep_PersonalBall)
	TObjectPtr<ADiscEntity> PersonalBall; // 0x1BA0
	UPROPERTY(Transient)
	TObjectPtr<ADiscEntity> LocalOnlyPersonalBall; // 0x1BA8
	UPROPERTY(ReplicatedUsing=OnRep_HeartCoreProxyVisibility)
	bool bHeartCoreProxyVisible = false; // 0x1BB0
	UPROPERTY(BlueprintAssignable)
	FA2OnServerOnlySettingsAndSafetyUpdated OnClientVersionOfServerOnlySettingsAndSafetyUpdated; // 0x1C08
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_ClientVersionOfServerOnlySettingsAndSafetyData, Transient, Category="A2")
	TArray<FA2SettingsAndSafetyPlayerEntry> ClientVersionOfServerOnlySettingsAndSafetyData; // 0x1C18
	UPROPERTY(BlueprintAssignable)
	FA2OnSettingsAndSafetyUpdated OnSettingsAndSafetyUpdated; // 0x1CC0
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Transient, Category="A2")
	FA2SettingsAndSafety SettingsAndSafetyData; // 0x1CD0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bMuteAllEnabled = false; // 0x1CF4
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bGhostAllEnabled = false; // 0x1CF5
	UPROPERTY(EditAnywhere, Category="A2")
	FA2PersonalBubbleConfig PersonalBubbleConfigs[3]; // 0x1CF8
	UPROPERTY(Replicated)
	bool bRuntimePersonalBubble = false; // 0x1D10
	UPROPERTY(Replicated)
	EA2PersonalBubbleSize RuntimePersonalBubbleSize; // 0x1D11
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> AnnouncerVolumeRTPC; // 0x1D18
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> MusicVolumeRTPC; // 0x1D28
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> SoundEffectsVolumeRTPC; // 0x1D30
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> VOIPVolumeRTPC; // 0x1D38
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FA2VisualEffectsSpeedLinesProperties SpeedLinesProperties; // 0x1D50
	UPROPERTY(ReplicatedUsing=OnRep_VivoxParticipantID)
	FString VivoxParticipantID; // 0x1E00

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION(BlueprintCallable, Category="A2")
	void AddImpulse(const FVector& move, bool bAddToPushOffMomentum); // thunk 0x1453a6eb0
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 AddItemToInventoryByGameplayTag(EA2ItemType InItemType, const FGameplayTag& InGameplayTag); // thunk 0x1453a6fa0
	UFUNCTION(BlueprintCallable, Category="A2")
	int32 AddItemToInventoryById(FName InItemId); // thunk 0x1453a7070
	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyMicSettings(); // thunk 0x1453a7110
	UFUNCTION()
	void ApplyPlayerName(const FString& Name) const; // thunk 0x1453a7130
	UFUNCTION(BlueprintCallable, Category="A2")
	void AttemptTakeOwnershipProp(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, bool isHolding, bool isLeftHandHolding); // thunk 0x1453a71d0
	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM, UWorld* world); // thunk 0x1453a7420
	UFUNCTION(BlueprintCallable, Category="A2")
	void ChangeCollisionType(FName newType); // thunk 0x1453a75e0
	UFUNCTION(Client, Reliable)
	void Client_DoSeparation(AVRPawn* separatingFrom, const FVector& separationVector); // thunk 0x1453a7ad0
	UFUNCTION(Client, Reliable)
	void Client_DoTackle(const FA2TackleEvent& TackleEvent, int8 TackleGeneration); // thunk 0x1453a7bc0
	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_EmitStatEvent(const FString& String, int32 I); // thunk 0x1453a7d70
	UFUNCTION(Client, Reliable)
	void Client_ExitLoadingScreen(); // thunk 0x1453a7e50
	UFUNCTION(Client, Reliable)
	void Client_GrabHeartBall(); // thunk 0x1453a7e70
	UFUNCTION(Client, Reliable)
	void Client_HitProp_Response(AActor* actor, bool success); // thunk 0x1453a7e90
	UFUNCTION(Client, Unreliable)
	void Client_NewSendServerSimResults(int32 SimIndex, int32 CommandFrame, const TArray<FBallSimBallState>& BallStates, const FFastRollbackPlayerState& FastPlayerState); // thunk 0x1453a7f60
	UFUNCTION(Client, Reliable)
	void Client_OnClimbActorResponse(AActor* grabbedActor, bool predictedTackleToGrabbed, bool appliedTackleToGrabbed, int8 expectedTackleGeneration); // thunk 0x1453a8120
	UFUNCTION(Client, Reliable)
	void Client_OnClimbedByOther(AActor* actor); // thunk 0x1453a8290
	UFUNCTION(Client, Reliable)
	void Client_OnHeartBallReset(bool bShouldPlaySound); // thunk 0x1453a8320
	UFUNCTION(Client, Unreliable)
	void Client_SendServerSimResults(const FBallSimState& State); // thunk 0x1453a83b0
	UFUNCTION(Client, Reliable, BlueprintCallable, Category="A2")
	void Client_SetQuestCompleted(const FString& String); // thunk 0x145308770
	UFUNCTION(Client, Reliable)
	void Client_TakeOwnership_Response(AActor* actor, bool success, bool isLeftHand); // thunk 0x1453a84d0
	UFUNCTION(Client, Reliable)
	void Client_TeleportTo(const FVector_NetQuantize& Location, const FRotator& Rotation); // thunk 0x1453a85f0
	UFUNCTION(Client, Reliable)
	void Client_UpdateBallIndicators(bool bEnable, ADiscEntity* Ball); // thunk 0x1453a86b0
	UFUNCTION(Client, Reliable)
	void Client_UpdatePersonalBallIndicator(bool bEnable, ADiscEntity* Ball); // thunk 0x1453a8780
	UFUNCTION(Client, Unreliable)
	void Client_UpdateWorldTime(double clientTimestamp, double serverTimestamp); // thunk 0x1453a8850
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientEquipIntegrityToolToPreferredHand(); // thunk 0x1453a7700
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientEquipItemById(FName InItemId, EA2ItemSlot InItemSlot); // thunk 0x1453a7730
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientEquipItemToPreferredHand(FName InItemId); // thunk 0x1453a7800
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientSetCosmeticData(const FCosmeticDataOutsideInventorySystem& NewCosmeticData); // thunk 0x1453a78a0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientUnequipItemById(FName InItemId); // thunk 0x1453a7940
	UFUNCTION(BlueprintCallable, Category="A2")
	bool ClientUnequipItemBySlot(EA2ItemSlot InItemSlot); // thunk 0x1453a79e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientWriteCosmeticPersistentDataThrottled(); // thunk 0x1453a7a70
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientWriteInventoryPersistentDataThrottled(); // thunk 0x1453a7a90
	UFUNCTION(BlueprintCallable, Category="A2")
	void ClientWriteSettingsAndSafetyPersistentDataThrottled(); // thunk 0x1453a7ab0
	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableGrabbingFor(float time); // thunk 0x1453a89c0
	UFUNCTION()
	void DoTackle(const FA2TackleEvent& TackleEvent); // thunk 0x1453a8a40
	UFUNCTION(BlueprintCallable, Category="A2")
	void EmitStatEventFromLocalClient(const FString& String, int32 I); // thunk 0x1453a8b10
	UFUNCTION()
	void FinishLoadingScreen(); // thunk 0x1453a8bf0
	UFUNCTION()
	FVector GetCameraForward(); // thunk 0x1453a8c30
	UFUNCTION(BlueprintPure, Category="A2")
	FA2CosmeticMaterialMetadata GetCosmeticMaterialMetadata() const; // thunk 0x1453a8cb0
	UFUNCTION()
	UA2CTFParticipantComponent* GetCTFParticipant() const; // thunk 0x1453a8c10
	UFUNCTION(BlueprintCallable, Category="A2")
	FLinearColor GetCurrentPlayerColor(); // thunk 0x1453a8d10
	UFUNCTION(BlueprintPure, Category="A2")
	double GetDiffFromServerTime(double timestamp) const; // thunk 0x1453a8d50
	UFUNCTION()
	bool GetEnableSoccerChin() const; // thunk 0x143373a30
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetEquippedColorPreset(FLinearColor& OutPrimaryColor, FLinearColor& OutSecondaryColor) const; // thunk 0x1453a8df0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetEquippedItemAtSlot(EA2ItemSlot InItemSlot, FA2ItemState& OutItem) const; // thunk 0x1453a8ef0
	UFUNCTION(BlueprintPure, Category="A2")
	bool GetEquippedItemIdAtSlot(EA2ItemSlot InItemSlot, FName& OutItemId) const; // thunk 0x1453a9020
	UFUNCTION(BlueprintPure, Category="A2")
	AModuleSlot* GetGamemodeSlot() const; // thunk 0x1453a9100
	UFUNCTION(BlueprintPure, Category="A2")
	UA2GravityComponent* GetGravityComponent() const; // thunk 0x1453a9130
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetHeadLocation() const; // thunk 0x1453a9150
	UFUNCTION(BlueprintPure, Category="A2")
	UStaticMeshComponent* GetHeartBallProxy() const; // thunk 0x1453a9180
	UFUNCTION()
	bool GetInTransitionZone() const; // thunk 0x1453a91b0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetItemsFromInventoryBySlot(EA2ItemSlot InItemSlot, TArray<FA2ItemState>& OutItems) const; // thunk 0x1453a91d0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetItemsFromInventoryByType(EA2ItemType InItemType, TArray<FA2ItemState>& OutItems) const; // thunk 0x1453a9320
	UFUNCTION()
	UGrabComponent* GetLeftGrabber() const; // thunk 0x1453a9470
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetLocalInstance(); // thunk 0x1453a9490
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetLocalInstanceWithWorld(UWorld* World); // thunk 0x1453a94b0
	/** shipping 0x1454e8da0[22284]: builds this frame's FBallSimPlayerInputs (hands, head, body, velocities), queues it on the ball sim and in
	 *  BallSimInputBuffer, and on the last sub-step sends the buffer to the server (Server_SubmitInputs). */
	void GenerateBallSimInput(int32 SimIndex, int32 Frame, bool bLastSubStep);
	/** shipping 0x1454e9930[22284]: whether the ball sim lets this player's contacts touch balls (replicated bCanHoldBall; true without an entity). */
	bool CanTouchBalls() const;
	/** CL 31419 0x1455a9ae0 (non-reflected; name INFERRED): false while the pawn takes part in a CTF game (CTFParticipant +0x1AA0 -> CTFGame +0xB0).
	 *  Gates the progression buttons (AA2ProgressionButtonActor::OnLocalButtonBeginOverlap). */
	bool CanUseProgressionButtons() const;
	UFUNCTION()
	static AVRPawn* GetLocalPlayer(UWorld* World); // thunk 0x1453a9540
	UFUNCTION()
	static int32 GetLocalPlayerIndex(UWorld* World); // thunk 0x1453a95d0
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetLocalVRPawn(UObject* WorldContextObject); // thunk 0x1453a9660
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetPawnTeamIndex() const; // thunk 0x1453a9700
	UFUNCTION(BlueprintPure, Category="A2")
	FA2PersonalBubbleConfig GetPersonalBubbleConfig() const; // thunk 0x1453a9730
	UFUNCTION(BlueprintPure, Category="A2")
	float GetPersonalBubbleInnerRadius() const; // thunk 0x1453a9770
	UFUNCTION(BlueprintPure, Category="A2")
	float GetPersonalBubbleOuterRadius() const; // thunk 0x1453a97a0
	UFUNCTION(BlueprintCallable, Category="A2")
	static AVRPawn* GetPlayer(UObject* WorldContextObject, int32 id); // thunk 0x1453a97d0
	UFUNCTION()
	static AVRPawn* GetPlayerByID(UWorld* world, int32 id); // thunk 0x1453a98a0
	UFUNCTION(BlueprintPure, Category="A2")
	int32 GetPlayerIndex() const; // thunk 0x1453a9970
	UFUNCTION()
	static FString GetPlayerName(UWorld* World, int32 ID); // thunk 0x1453a9990
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetPlayerNameDecoration(EA2NameTagDecoration DecorationType) const; // thunk 0x1453a9aa0
	UFUNCTION(BlueprintPure, Category="A2")
	FString GetPlayerNameFromState() const; // thunk 0x1453a9b80
	UFUNCTION()
	static FVector GetPositionByID(UWorld* world, int32 id); // thunk 0x1453a9c00
	UFUNCTION(BlueprintPure, Category="A2")
	APlayerRenderer* GetRenderer() const; // thunk 0x1453a9ce0
	UFUNCTION()
	UGrabComponent* GetRightGrabber() const; // thunk 0x1453a9d10
	UFUNCTION(BlueprintPure, Category="A2")
	double GetServerWorldTime() const; // thunk 0x1453a9d30
	UFUNCTION(BlueprintPure, Category="A2")
	double GetServerWorldTimeDelta() const; // thunk 0x1453a9d60
	UFUNCTION()
	FMatrix GetSocketTransform(const FName& SocketName); // thunk 0x1453a9dc0
	UFUNCTION()
	FString GetStoredName() const; // thunk 0x1453a9ef0
	UFUNCTION(BlueprintPure, Category="A2")
	UA2PlayerTeamComponent* GetTeamComponent() const; // thunk 0x1453a9f70
	UFUNCTION()
	static int32 GetTeamIndexByID(UWorld* world, int32 id); // thunk 0x1453a9f90
	UFUNCTION(BlueprintPure, Category="A2")
	FVector GetVRPawnVelocity() const; // thunk 0x1453aa090
	UFUNCTION()
	void GripBroken(bool isLeftHand); // thunk 0x1453aa150
	UFUNCTION()
	void HandleGamemodeBegun(); // thunk 0x1453aa3f0
	UFUNCTION()
	void HandleGamemodeStopped(); // thunk 0x1453aa410
	UFUNCTION()
	void HandleSpawnPointOverride(); // thunk 0x1453aa430
	UFUNCTION()
	bool IsCameraAlignedWithVector(const FVector& Vector, float DesiredDot); // thunk 0x1453aa450
	UFUNCTION()
	bool IsInMyParty() const; // thunk 0x1453aa540
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsItemEquippedAtSlot(EA2ItemSlot InItemSlot) const; // thunk 0x1453aa570
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsOverlappingAnyPersonalBubble() const; // thunk 0x1453aa600
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsPersonalBubbleEnabled() const; // thunk 0x1453aa630
	UFUNCTION()
	bool IsPointNearCenterOfCamera(const FVector& Position, float DesiredDot); // thunk 0x1453aa660
	UFUNCTION()
	bool IsPositionNearSocket(const FVector& Pos, const FName& SocketName, float NearDistance); // thunk 0x1453aa750
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsTouchUIEnabled() const; // thunk 0x1453aa890
	UFUNCTION(BlueprintCallable, Category="A2")
	bool LocalUnequipItemById(FName InItemId); // thunk 0x1453aaa20
	UFUNCTION(BlueprintCallable, Category="A2")
	bool LocalUnequipItemBySlot(EA2ItemSlot InItemSlot); // thunk 0x1453aaac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void MakeHandsSlipperyFor(float time); // thunk 0x1453aab90
	UFUNCTION(NetMulticast, Reliable)
	void Multicast_DiscInteractionEvent(const FVector& pos, const FString& initiatedPlayer, double lastTimestamp, double newTimestamp, const FString& reason); // thunk 0x1453aac10
	UFUNCTION()
	void OnControllerChanged(APawn* pawn, AController* oldController, AController* newController); // thunk 0x1453aaf30
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnDebugMovementToggled(bool isActive);
	UFUNCTION()
	void OneTimeSetQuestDataInitialized(const FAAPlayerQuestInstance& QuestProgression); // thunk 0x1453ac010
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnGrabBoosted(bool isLeftHand);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnHeadImpact(const FVector& impactVelocity);
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftUIBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453ab060
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftUIEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1453ab2c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnLeftUIHoverBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453ab420
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnPlayerTackled(const FA2TackleEvent& TackleEvent);
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnProperBeginBlueprint();
	UFUNCTION()
	void OnRep_ClientVersionOfServerOnlySettingsAndSafetyData(const TArray<FA2SettingsAndSafetyPlayerEntry>& Old); // thunk 0x1453ab680
	UFUNCTION()
	void OnRep_CurrentRollbackSimulationOutline(); // thunk 0x1453ab730
	UFUNCTION()
	void OnRep_Freezing() const; // thunk 0x1453ab770
	UFUNCTION()
	void OnRep_Health() const; // thunk 0x1453ab790
	UFUNCTION()
	void OnRep_HeartCoreProxyVisibility() const; // thunk 0x1453ab7b0
	UFUNCTION()
	void OnRep_PersonalBall(); // thunk 0x1453ab7d0
	UFUNCTION()
	void OnRep_VivoxParticipantID(); // thunk 0x1453ab7f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightUIBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453ab810
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightUIEndOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x1453aba70
	UFUNCTION(BlueprintCallable, Category="A2")
	void OnRightUIHoverBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453abbd0
	UFUNCTION()
	void PlayerConfigNetVarsChanged(); // thunk 0x1453ac470
	UFUNCTION()
	void ReceiveGripAction(AVRPawn* OwnerPawn, URollbackGrabberRef* Grabber, bool ActionState); // thunk 0x1453ac4e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RefreshOnlineInventory(); // thunk 0x1453ac5f0
	UFUNCTION()
	void ReleaseHeldCosmetic(bool UseLeftHand); // thunk 0x1453ac630
	UFUNCTION(BlueprintCallable, Category="A2")
	void ReleaseMagnetHands(bool bLeftHand, bool bRightHand, bool bStartDisableMagnetHandsTimer); // thunk 0x1453ac6c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void RemoveInventoryItemsGivenByQuestProgression(); // thunk 0x1453ac7f0
	UFUNCTION(BlueprintCallable, Category="A2")
	bool RemoveItemFromInventoryByGameplayTag(EA2ItemType InItemType, const FGameplayTag& InGameplayTag); // thunk 0x1453ac810
	UFUNCTION(BlueprintCallable, Category="A2")
	bool RemoveItemFromInventoryById(FName InItemId); // thunk 0x1453ac8e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ResetAudioSettings(); // thunk 0x1453ac9a0
	UFUNCTION()
	void ResetImpulse(); // thunk 0x1453ac9c0
	UFUNCTION()
	void ResetRotationMode(); // thunk 0x1453ac9e0
	UFUNCTION(Server, Reliable)
	void Server_ApplyParty(APartyBoxActor* PartyBox); // thunk 0x1453acde0
	UFUNCTION(Server, Reliable)
	void Server_AttemptTakeOwnership(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, bool isHolding, bool isLeftHandHeld, double timestamp); // thunk 0x1453ace70
	UFUNCTION(Server, Reliable)
	void Server_AttemptTakeOwnershipOfLevelEditor(AVRPlayerController* avrPlayerController); // thunk 0x1453ad070
	UFUNCTION(Server, Reliable)
	void Server_AttemptTakeOwnershipOfSpectatorManager(AVRPlayerController* avrPlayerController); // thunk 0x1453ad100
	UFUNCTION(Server, Reliable)
	void Server_DisableHeartballGrabbing(); // thunk 0x1453ad190
	UFUNCTION(Server, Reliable)
	void Server_ForceDeathFromClient(); // thunk 0x1434a1de0
	UFUNCTION(Server, Reliable)
	void Server_HitProp(AActor* actor, AActor* previousOwner, double lastSeenTimestamp, double timestamp, const FVector& position, const FVector& force); // thunk 0x1453ad1b0
	UFUNCTION(Server, Reliable)
	void Server_KillHeartBall(ADiscEntity* Disc); // thunk 0x1453ad3c0
	UFUNCTION(Server, Reliable)
	void Server_NotifyBallGrabbed(ACTFBall* Flag); // thunk 0x1453ad450
	UFUNCTION(Server, Reliable)
	void Server_NotifyBallReleased(ACTFBall* Flag); // thunk 0x1453ad4e0
	UFUNCTION(Server, Reliable)
	void Server_NotifyPlayerEnteredArena(const FString& NewSlotID); // thunk 0x1453ad570
	UFUNCTION(Server, Reliable)
	void Server_NotifyPlayerLeftArena(const FString& NewSlotID); // thunk 0x1453ad610
	UFUNCTION(Server, Reliable)
	void Server_OnClimbActor(const FVector& GrabberPlayerVelocity, AActor* grabbedActor, bool success, bool predictedSeparation, bool predictedTackle, bool predictedTackleInitiator, bool predictedForceRelease, const FVector& PredictedTackleMomentum); // thunk 0x1453ad6b0
	UFUNCTION(Server, Reliable)
	void Server_ReadServerOnlySettingsAndSafetyPersistentData(AVRPlayerController* ReadingPlayerController); // thunk 0x14349d990
	UFUNCTION(Server, Reliable)
	void Server_RegisterPawnForSettingsAndSafety(); // thunk 0x1436ace90
	UFUNCTION(Server, Reliable)
	void Server_RequestExitLoadingScreen(); // thunk 0x1453ad930
	UFUNCTION(Server, Unreliable)
	void Server_RequestWorldTime(double clientTimestamp); // thunk 0x1453ad950
	UFUNCTION(Server, Reliable)
	void Server_SendDeviceMetrics(const FString& OSVersion, const FString& DeviceType); // thunk 0x1453ad9e0
	UFUNCTION(Server, Unreliable)
	void Server_SendNetMetrics(float AverageFPS, uint32 SlowFrames, float PacketLossIn, float PacketLossOut, uint32 BandwidthIn, uint32 BandwidthOut, uint32 JitterMS); // thunk 0x1453adae0
	UFUNCTION(Server, Unreliable)
	void Server_SendPhysicsPropData(AActor* actor, const FReplicatedPhysicsObjectData& data); // thunk 0x1453add00
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_SendTriggerStateDataWithStartLocAndDir(AActor* Actor, bool bNewTriggerState, const FVector& Start, const FVector& Direction); // thunk 0x1453ade40
	UFUNCTION(Server, Reliable)
	void Server_SetHeartCoreProxyVisibility(const bool bIsVisible); // thunk 0x1453adfb0
	UFUNCTION(Server, Reliable)
	void Server_SetOptimizedPathToFollow(const TArray<FVector_NetQuantize>& NewPathToFollow); // thunk 0x1453ae040
	UFUNCTION(Server, Reliable)
	void Server_SetPersonalBubble(const bool bEnabled); // thunk 0x1453ae0e0
	UFUNCTION(Server, Reliable)
	void Server_SetPersonalBubbleSize(const EA2PersonalBubbleSize Size); // thunk 0x1453ae170
	UFUNCTION(Server, Reliable)
	void Server_SetPlatformPlayerName(const FString& Name); // thunk 0x1453ae1f0
	UFUNCTION(Server, Reliable)
	void Server_SocketGrabbable(UGrabbableSocketComponent* Socket, UGrabbableComponent* GrabbableComponent); // thunk 0x1453ae290
	UFUNCTION(Server, Reliable)
	void Server_SpawnBall(TSubclassOf<ADiscEntity> BallClass, const FVector& Location, const FVector& StartingVelocity, const FVector& AngularVelocity); // thunk 0x1453ae360
	UFUNCTION(Server, Reliable)
	void Server_SpawnHeartBall(const FVector& Location); // thunk 0x1453ae530
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ToolTaken(AA2ToolBase* Tool); // thunk 0x143d338c0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void Server_ToolTriggerAction(AA2ToolBase* Tool, AVRPawn* OwnerPawn, UGrabComponent* Grabber, bool ActionState, EControllerHand Hand); // thunk 0x1453ae5b0
	UFUNCTION(Server, Reliable)
	void Server_UpdateDiscLastTouchedPosition(AActor* Actor); // thunk 0x1453ae760
	UFUNCTION(Server, Reliable)
	void Server_WriteServerOnlySettingsAndSafetyPersistentData(AVRPlayerController* SavingPlayerController, const TArray<FA2SettingsAndSafetyPlayerEntry>& NewClientVersion); // thunk 0x1453ae7f0
	UFUNCTION(Server, Reliable)
	void ServerBroadcastGrabbed(UGrabbableComponent* grabbableComponent, bool bIsLeftHand); // thunk 0x1453aca60
	UFUNCTION(Server, Reliable)
	void ServerBroadcastReleased(UGrabbableComponent* grabbableComponent, bool bIsLeftHand); // thunk 0x1453acb30
	UFUNCTION(Server, Reliable)
	void ServerBroadcastThrown(UGrabbableComponent* grabbableComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity, bool bIsLeftHand); // thunk 0x1453acc00
	UFUNCTION()
	void SetEnableSoccerChin(bool bNewEnableSoccerChin); // thunk 0x142dbedb0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGhostAllFromClient(const bool InbGhostAllEnabled); // thunk 0x1453ae8e0
	UFUNCTION(BlueprintCallable, Category="A2")
	static void SetGhostForPawnFromClient(AVRPawn* Pawn, const bool bEnable); // thunk 0x1453ae970
	UFUNCTION()
	void SetHandReorientationParams(const FHandReorientationParams& newParams); // thunk 0x1453aea30
	UFUNCTION()
	void SetHeartBall(ADiscEntity* Ball); // thunk 0x1453aeb00
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIgnoreActorWhileMoving(AActor* Actor, bool shouldIgnore); // thunk 0x1453aeb90
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetIgnoreComponentWhileMoving(UPrimitiveComponent* mesh, bool shouldIgnore); // thunk 0x1453aec60
	UFUNCTION()
	void SetInTransitionZone(bool bNewInTransitionZone); // thunk 0x1453aed30
	UFUNCTION()
	void SetLocalClientPersonalBall(ADiscEntity* Ball); // thunk 0x1453aedc0
	UFUNCTION()
	void SetManualReorientationScale(float newManualReorientationScale); // thunk 0x1453aee50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetMuteAllFromClient(const bool InbMuteAllEnabled); // thunk 0x1453aeed0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPersonalBubble(const bool bEnabled); // thunk 0x1453aef60
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPersonalBubbleSize(const EA2PersonalBubbleSize Size); // thunk 0x1453aeff0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPlayerNameDecoration(const FString& InNameDecoration, EA2NameTagDecoration DecorationType); // thunk 0x1453af070
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetQuestCompletedFromLocalClient(const FString& String); // thunk 0x1453af150
	UFUNCTION()
	void SetReorientationSpeed(float newReorientationSpeed); // thunk 0x1453af2c0
	UFUNCTION()
	void SetReplicatedPersonalBall(ADiscEntity* Ball); // thunk 0x1453af340
	UFUNCTION()
	void SetRotationMode(ERotationMode newRotationMode, bool bSetAsDefault, bool bSetRotationModeAfterNextTouch); // thunk 0x1453af3d0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetVelocity(const FVector& vel, bool ignoreLimit); // thunk 0x1453af610
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetWidgetInteractionActive(const bool bActive); // thunk 0x1453af700
	UFUNCTION()
	void SpawnTestBall(); // thunk 0x1453af7b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartTryMuteForOtherPawnsLoop(); // thunk 0x1453afae0
	UFUNCTION()
	void SwapEquippedItems(EA2ItemSlot SlotA, EA2ItemSlot SlotB); // thunk 0x1453afb40
	UFUNCTION()
	void SwapEquippedItemsWithHand(EA2ItemSlot HandSlot, bool IsLeft, EA2ItemSlot OtherSlot); // thunk 0x1453afc10
	UFUNCTION()
	void TakeAnyDamageOnServer(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser); // thunk 0x1453afd20
	UFUNCTION(BlueprintCallable, Category="A2")
	void TeleportPawn(const FVector& DestLocation, const FRotator& DestRotation); // thunk 0x1453afec0
	UFUNCTION()
	void UpdateAllBallIndicatorsInGamemode(bool bEnable); // thunk 0x1453b0790
	UFUNCTION()
	void UpdateBallIndicators(bool bEnable, ADiscEntity* Ball); // thunk 0x1453b0820
	// ---- reconstructed (non-reflected) ----
	AVRPawn();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void Tick(float DeltaSeconds) override;
	virtual bool IsNetRelevantFor(const AActor* RealViewer, const AActor* ViewTarget, const FVector& SrcLocation) const override;
	virtual void TeleportSucceeded(bool bIsATest) override;
	virtual void NotifyControllerChanged() override;
	virtual void PawnClientRestart() override; // slot 250, 0x1455bb3c0
	virtual bool IsLocallyControlled() const override;

	// TODO(ida31419): CL 31419 moved ITicketHolder from AVRPawn to UA2PlayerTeamComponent (reflection: AVRPawn implements only LuauPlugin@+0x328 and ImGuiDebuggable@+0x330). Reconstruct these slots there from the 31419 binary; the 22284 AVRPawn overrides follow.
#if 0 // CL 22284 reference, not compiled
	// ITicketHolder (shipping secondary vtable 0x14854d568[22284]). Slots 2,5,7,8,29,31,36 are overridden by the Client_* UFUNCTIONs above.
	virtual int8 GetTicketTeamIndex() const override;
	virtual int32 GetCurrentTicket() const override;
	virtual FString GetTicketHolderName() const override;
	virtual void SetCurrentTicket(int32 Ticket) override;
	virtual void SetTicketTeamIndex(uint8 TeamIndex) override;
	virtual void SetArenaSignUpAlertReceived(bool bReceived) override;
	virtual bool GetArenaSignUpAlertReceived() const override;
	virtual void SetTicketModuleSlot(AModuleSlot* Slot) override;
	virtual FTeamColor GetTicketPreferredTeam() const override;                     // slot 11
	virtual void SetTicketTeamColor(const FTeamColor& TeamColor, int8 TeamIndex) override; // slot 15
	virtual void SetTicketWasWaiting(bool bWaiting) override;                       // slot 16
	virtual FString GetTicketSlotID() const override;                               // slot 20
	virtual bool GetTicketWasWaiting() const override;                              // slot 21
	virtual AModuleSlot* GetTicketModuleSlot() const override;                      // slot 25
	virtual void SetTicketCollisionType(FName CollisionType) override;              // slot 32
	virtual void DisableTicketHolderGrabbing(float Time) override;                  // slot 33
	virtual FVector GetTicketHolderGravityDirection() const override;               // slot 34
	virtual void SetTicketHolderVelocity(FVector Velocity, bool bIgnoreLimit) override; // slot 35
#endif // CL 22284 reference
	static AVRPawn* LocalInstance;                                  // shipping global qword_149C5BA70
	static TMap<int32, AVRPawn*> LocalPawnByWorld;                  // shipping global map @0x1496de0e0 (world instance key -> local pawn)
	static TMap<int32, TMap<int32, AVRPawn*>> PlayersByWorld;       // shipping global map @0x1496de090 (world instance key -> player index -> pawn)
	/** Key used by the static per-world maps (-10 none/editor, -11 editor preview, -2 game, -1 editor ctx, else PIE instance). */
	static int32 GetWorldInstanceKey(const UWorld* World);

	/** Native multicast fired when this pawn enters / leaves an arena slot (shipping +0x1250 / +0x1268). */
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnPawnArenaSlotEvent, const FString& /*SlotID*/);
	/** Static multicast fired for any pawn entering / leaving an arena slot (shipping globals 0x1496fa770 / 0x1496fa788). */
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAnyPawnArenaSlotEvent, AVRPawn* /*Pawn*/, const FString& /*SlotID*/);
	static FOnAnyPawnArenaSlotEvent OnAnyPlayerEnteredArena;
	static FOnAnyPawnArenaSlotEvent OnAnyPlayerLeftArena;

	/** Builds the "no preference" team color used when a pawn has no team (shipping FTeamColor ctor 0x14471f210). */
	static FTeamColor MakeNoPreferenceTeamColor();

	/** shipping 0x145501f40[22284]; called by AVRPlayerController::Server_SetVivoxParticipantID_Implementation. */
	void SetVivoxParticipantID(const FString& NewParticipantID);

	/** shipping 0x1455a4940; called by AVRPlayerController::Tick */
	void SetControllerState(const FVRControllerState& State, const FVector& HeadDelta);
	FVRControllerState ControllerState;                 // shipping +0x358 (copied from AVRPlayerController every Tick)
	FVector ControllerHeadDelta = FVector::ZeroVector;  // shipping +0x578
	/** shipping 0x145579390: SetHapticsByValue on vrController unless that hand already plays a haptic effect. */
	void PlayControllerHaptics(EControllerHand Hand, float Frequency, float Amplitude);
	/** shipping 0x1454ea1b0[22284] (name inferred): entity's FA2PlayerTransformsFragment CurrentHMDRotation (+0x180), else FRotator::ZeroRotator. Called by AA2PlayerProxy. */
	const FRotator& GetCurrentHMDRotation() const;

private:
	/** shipping sub_1454E71C0: force-release both grabbers and the climber, and block grabbing for at least Time seconds. */
	void DisableGrabbingInternal(float Time);
	/** shipping sub_1454EB150 (31 callers): returns CurrentTeamIndex (or -1 when invalid). */
	int8 GetTeamIndexInternal() const;
	/** shipping sub_145425A80 + sub_144754EA0: the entity's FA2PlayerCosmeticsFragment. */
	FA2PlayerCosmeticsFragment* GetCosmeticsFragment() const;
	/** shipping sub_1454F0E00 */
	bool LocalEquipItemByIdInternal(FName InItemId, EA2ItemSlot InItemSlot); // shipping 0x1455b7850 (CL 31419 hand slots spawn the wieldable)
	/** shipping 0x1455b7690 (name INFERRED): LocalEquipItemByIdInternal, then each LinkedItemIds entry into the first supported slot not already holding it. */
	bool LocalEquipItemById(FName InItemId, EA2ItemSlot InItemSlot);
	/** shipping 0x1455b8300 (name INFERRED): clears the first slot holding the item (destroying a hand wieldable). */
	bool LocalUnequipItemByIdInternal(FName InItemId);
	/** shipping 0x1455b7fe0 (name INFERRED): like LocalUnequipItemByIdInternal but clears every slot holding the item. */
	bool LocalUnequipItemFromAllSlots(FName InItemId);
	/** shipping 0x1455b14f0 (name INFERRED): copies the catalog state of the item in InItemSlot; false when the slot is empty or unknown. */
	bool GetItemFromInventoryBySlot(EA2ItemSlot InItemSlot, FA2ItemState& OutItem) const;
	/** shipping 0x1455c6de0 (name INFERRED): puts the item in the hand slot (LeftHand / RightHand) into that hand as a pooled grabbable,
	 *  or releases what the hand holds when the slot is empty. Only with a ball sim manager (+0x1658). */
	void RefreshHandItemGrab(bool bLeftHand);
	/** shipping 0x1455b63e0 (name INFERRED): Location is within Radius of the renderer's SocketName (UA2AnimationSubsystem 0x1453c7950, world space). */
	bool IsNearSocket(const FVector& Location, const FName& SocketName, float Radius) const;
	/** shipping 0x1455cd5e0 (name INFERRED): grip pressed with an empty hand slot: takes the item from the body socket the hand is at. */
	void TakeItemFromBodySocket(bool bLeftHand, const FVector& HandLocation, bool& bCooldown, EA2ItemSlot HandSlot, EA2ItemSlot& HomeSlot, FTimerHandle& CooldownTimer);
	/** shipping 0x1455cd950 (name INFERRED): grip released with an item in hand: stores it in the body socket the hand is at, else ReleaseHeldCosmetic. */
	void StoreItemInBodySocket(bool bLeftHand, const FVector& HandLocation, bool& bCooldown, EA2ItemSlot HandSlot, EA2ItemSlot& HomeSlot, FTimerHandle& CooldownTimer);
	/** The 1 s cooldown timer both helpers start (lambda 0x143e909a0 clears the flag; rate 1.0 0x1473e991c, no loop, first delay -1). */
	void StartGripSwapCooldown(bool& bCooldown, FTimerHandle& CooldownTimer);
	/** shipping sub_1454EFC70 */
	bool IsCosmeticMaterialMetadataUnchanged(const FA2CosmeticMaterialMetadata& NewMetadata) const;
	/** shipping sub_14542CE10 + sub_145425A80 + sub_144754EA0: the entity's FA2PlayerTransformsFragment. */
	FA2PlayerTransformsFragment* GetTransformsFragment() const;
	/** shipping sub_1454EFC20 */
	bool IsTackleGenerationCurrent() const;
	/** shipping sub_1454E2430: write ItemSlots to UA2PersistenceSubsystem (timer target of ClientWriteInventoryPersistentDataThrottled). */
	void WriteInventoryPersistentData();
	/** shipping sub_1454E2820: write SettingsAndSafetyData to UA2PersistenceSubsystem. */
	void WriteSettingsAndSafetyPersistentData();
	/** shipping sub_1455018D0: Server_RequestWorldTime(GetWorld()->TimeSeconds) (looping timer target set up in BeginPlay). */
	void RequestWorldTime();
	/** shipping 0x1455a4660 (name INFERRED): vrController->SetHapticsByValue for Hand (0 left) unless a haptic effect is playing on that
	 *  hand (APlayerController::ActiveHapticEffect_Left/Right) or the hand's suppress flag (+0x1750/+0x1751) is set. */
public:
	void SetHandHapticsByValue(uint8 Hand, float Frequency, float Amplitude);
	/** shipping 0x1455c6320 (name INFERRED): renderer HUD canvas (+0x4A8) mic-muted icon. */
	void SetHUDMicMutedIconVisible(bool bVisible);
private:
	/** shipping 0x1455ce570 (name INFERRED): fades other players' pawns by distance / personal bubble (non-local pawns only). */
	void UpdatePersonalBubbleFade(float DeltaSeconds);
	/** shipping 0x1455ce2d0 (name INFERRED): client net-metrics sampling, Server_SendNetMetrics every 1350 frames. */
	void UpdateNetMetrics(float DeltaSeconds);
	/** shipping 0x1455cb550 (name INFERRED): local player's rollback step: controller state -> FRollbackPlayerInputs, UA2RollbackPlayer::Simulate,
	 *  pawn placement and the replicated / presentation state derived from it. */
	void TickLocalRollback(float DeltaSeconds);
	/** 0x1455bea40 (name INFERRED): sphere overlap (touches only) at Hand, Radius; records the overlapped actors / primitives in ActiveHandOverlaps. */
	void UpdateHandOverlaps(USphereComponent* Hand, float Radius);
	/** 0x1455bd340 (name INFERRED): end / begin overlap events between the hand overlaps of the last frame and this one, then rolls the frame. */
	void DispatchHandOverlapEvents();
	/** 0x1455c5ba0 (name INFERRED): while a hand's touch-UI buffer is on, keeps that hand's palm at least half a UI-collision radius in front of
	 *  the touched plane (hand scene component and the transforms fragment). */
	void ClampHandsToTouchUIPlanes();
	/** 0x1455be760 (name INFERRED): trigger press / release: OnTriggerAction, the held tool's server trigger, a held mass attractor and the
	 *  wielded tool behaviour. */
	void UpdateTriggerActions(const FVRControllerState& State);
	/** 0x1455c5250 (name INFERRED): a hand holding a constrained grabbable is moved onto its grab point; once released the offset decays. */
	void SnapHandsToConstrainedGrabs();
	FVector ConstrainedGrabHandOffsets[2] = { FVector::ZeroVector, FVector::ZeroVector }; // shipping +0x638 / +0x650 (non-reflected)
	bool bTickRollbackWhileFadedOut = false; // shipping +0xFA8 non-reflected (name INFERRED; writer not identified): Tick runs the local rollback step even while the transition fade is black
	/** shipping sub_145501900: local pawn only; moves both hand collisions to the head and resets the per-hand movement state. */
	void ResetHandCollisions();
	/** shipping sub_14543C900: drop a rejected local ownership claim on a physics prop (force release, LocalOwnerPingOverride = -1, OnRep_Data). */
	static void RevertPhysicsSyncOwnershipClaim(UA2PhysicsSync* Sync);
	/** shipping sub_1454DD5C0: copy the UA2GameInstance::CosmeticMaterialMetadataTable row named CosmeticData.PreferredTeamColor.TeamName into CosmeticData.MaterialMetadata. */
	void ApplyCosmeticMaterialData();
	/** shipping sub_1454F0650: add every catalog item of an online bundle to the inventory; with bEquip, also equip it in its default slot. */
	void GrantItemBundle(FName BundleId, bool bEquip, bool bDefaultSet); // CL 31419 0x1455b6e20
	void DestroyRegrabComponents(); // CL 31419 0x1455ae7a0 (name INFERRED)

	// ---- local movement update (shipping 0x145507980[22284]) and its AVRPawn callees ----
	/** shipping 0x145507980[22284]: called from Tick (locally controlled) with copies of ControllerState and ControllerHeadDelta. HeadDelta is not read. */
	void UpdateLocalMovement(FVRControllerState State, FVector HeadDelta, float DeltaSeconds);
	/** shipping 0x1454FEB70[22284] (0x2d60 bytes): rotation-mode update (mc helper #50: all 10 rotationMode cases). */
	void UpdateRotation(const FVRControllerState& State, float DeltaSeconds);
	/** shipping 0x1454FDCF0[22284]: yaw the actor about its up vector by TurnInput * SmoothQuatTurnSpeed * dt (deadzone 0x1495DFB18[22284]). */
	void ApplySmoothQuatTurn(float TurnInput, float DeltaSeconds);
	/** shipping 0x1454FD130[22284] (0xbb9 bytes): thruster update (hand-forward thrust, speed falloff, de-accel, gravity cancel). */
	void UpdateThrusters(float LeftThrusterValue, float RightThrusterValue, float DeltaSeconds);
	/** shipping 0x1454F6150[22284] (0xaf3 bytes): big booster update (direct force, or charge-and-release impulse with haptics). */
	void UpdateBigBooster(bool bBigBoosterInput, float DeltaSeconds);
	/** shipping 0x1454F7710[22284] (0x8a2 bytes): grab boost update (arm on grip, fire on release from the hand's relative velocity). */
	void UpdateGrabBoost(bool bLeftGrip, bool bRightGrip);
	/** shipping 0x1454F6C50[22284] (0xac0 bytes): climbing movement (conveyor/grind rail, root move, grip-broken release). ComputeGrabOffset
	 *  (friend access to UGrabComponent) and the UA2PlayerEntity velocity getter 0x145427D90[22284] are wired. */
	void UpdateClimbing(float DeltaSeconds);
	/** shipping 0x1454FE010[22284] (name inferred): decays PushOffMomentum once SurfaceContactTimer >= 0.5 (UpdateClimbing, UpdateHandCollisions). */
	void DecayPushOffMomentum(float DeltaSeconds, const FVector& Move);
	/** shipping 0x1454F7FC0[22284] (0x47b5 bytes): hand-collision move (4th arg not read). Prologue, loop 1 (per-hand sweep, side assist,
	 *  push-off, contact correction), root move, loop 2, the two sampler writes, push-off / gravity / friction climb (mc #54), loop 3 (mc #58) and tail are real
	 *  (sliding solver, palm stop 0x1454DC350[22284], renderer 0x145440B80[22284], haptics 0x1454FC780[22284] included). */
	void UpdateHandCollisions(float DeltaSeconds, const FVector& MoveDelta, void* UnknownOut);
	/** shipping 0x14550C530[22284] (name inferred): rebuilds HandSurfaceStates[2] from UA2Config, grip and grab state. */
	void BuildHandSurfaceStates();
	/** shipping 0x14550C020[22284] (name inferred): physical-material and slide/paddle/carve state of one hand's contact. */
	void UpdateHandContactState(int32 Hand);
	/** shipping 0x1454F18F0[22284] (name inferred): sweeps one hand collision to Target; OutHit / OutSecondaryHit, then UpdateHandContact. */
	void SweepHandCollision(int32 Hand, float DeltaSeconds, const FTransform& Target, FHitResult& OutHit, FHitResult& OutSecondaryHit);
	/** shipping 0x1454EEA60[22284] (name inferred): stores the sweep result in HandContacts[Hand] (Hit, bColliding, slide flags). */
	void UpdateHandContact(int32 Hand, FHitResult Hit, FHitResult SecondaryHit, float DeltaSeconds);
	/** shipping 0x14554cd00 (name inferred): copy of Hit with ImpactNormal replaced by a 100-unit WorldStatic line trace from the hand. */
	FHitResult RetraceHandImpactNormal(int32 Hand, const FHitResult& Hit);
	/** shipping 0x1454F1280[22284] (name inferred): magnet-hand side assist; line trace along Direction, pulls toward a static mesh hit. */
	bool TrySideHandAssist(FTransform HandTransform, FVector Direction, float DeltaSeconds);
	/** shipping 0x1455a9e40 (name inferred): push-off velocity from the hand velocity delta, PushOffMomentum and the push-off curves. */
	FVector ComputePushOffVelocity(const FVector& Delta);
	/** shipping 0x1454ED8C0[22284] (name inferred): is the hand controller moving along the contact surface. */
	bool IsHandMovingAlongSurface(int32 Hand, const FVector& SurfaceNormal);
	/** shipping 0x1454EDF10[22284] (name inferred): hand paddle check used by UpdateHandContact (mc helper #50). */
	bool IsHandPaddling(int32 Hand, const FVector& SurfaceNormal);
	/** shipping 0x1454EC8F0[22284] (0xfc2 bytes, name inferred): carving check used by UpdateHandContactState (mc helper #54; SurfaceNormal is not read). */
	bool IsHandCarving(int32 Hand, const FVector& SurfaceNormal);
	/** shipping 0x1454E0820[22284] (name inferred): may this hand slide (friction, regrab cooldown, magnet hands, zero-g, surface angle). */
	bool IsHandSlideAllowed(int32 Hand);
	/** shipping 0x1454E9F60[22284] (name inferred): angle in degrees between the hand contact normal and -gravity. */
	float GetHandContactSurfaceAngle(int32 Hand);
	/** shipping 0x1454EA290[22284] (name inferred): Hit.ImpactNormal flipped to face Hit.Normal. */
	FVector GetHitContactNormal(const FHitResult& Hit) const;
	/** shipping 0x1454EB1C0[22284] (name inferred): hit physical material (weak PhysMaterial, else the component body's simple material). */
	UPhysicalMaterial* GetHitPhysicalMaterial(const FHitResult& Hit) const;
	/** shipping 0x1454E9D70[22284] (name inferred): hand transform + per-hand palm collision offset. */
	FTransform GetHandCollisionTransform(EControllerHand Hand, bool bWorld) const;
	/** shipping 0x1454EA060[22284] (name inferred): hand scene transform during the movement update, else the entity fragment copy. */
	FTransform GetHandTransform(EControllerHand Hand, bool bWorld) const;
	/** shipping 0x1454EA830[22284] / 0x1454EBFF0[22284] / 0x1455b1db0 / 0x1455b3570 (names inferred): FA2PlayerTransformsFragment hand transforms. */
	const FTransform& GetFragmentLeftHandTrans() const;
	const FTransform& GetFragmentRightHandTrans() const;
	const FTransform& GetFragmentLeftHandTransWorld() const;
	const FTransform& GetFragmentRightHandTransWorld() const;
	/** shipping 0x1454EA210[22284] (name inferred): FA2PlayerTransformsFragment CurrentHeadTransWorld (+0x1A0), else FTransform::Identity. */
	const FTransform& GetFragmentHeadTransWorld() const;
	/** shipping 0x1454EF430[22284] (name inferred): root collision hit response (head bounce: OnHeadImpact events, restitution/friction SetVelocity). */
	void HandleRootCollisionHit(const FHitResult& Hit);
	/** shipping 0x1454E0920[22284] / 0x1454EE540[22284] / 0x1455b0cd0 (names inferred): UpdateHandCollisions tail. */
	void UpdateSoccerChin();
	/** shipping 0x14552ec10 (name inferred): nearest standable static-mesh hit within 2 * bigChinDistance (UpdateSoccerChin). */
	FHitResult FindSoccerChinFloorHit(const TArray<FHitResult>& Hits) const;
	void UpdateSoccerChinLowerBody(float DeltaSeconds); // xmm1 = DeltaSeconds (0x1454fc6c1[22284])
	void PostHandCollisionUpdate(float DeltaSeconds);   // xmm1 = DeltaSeconds (0x1454fc6cc[22284])
public:
	// ---- Climbing (names inferred; called by UGrabComponent::TryGrab / ReleaseGrabbed and the climb RPCs) ----
	/** shipping 0x1454DD820[22284]: starts climbing Grabbable with Grabber; resolves climbing onto another player (separation / tackle). False = no climb. */
	bool BeginClimb(UGrabbableComponent* Grabbable, UGrabComponent* Grabber);
	/** shipping 0x1454E7470[22284]: ends the climb held by Grabber; unless a new grab follows, converts the hand fling into pawn velocity. */
	void EndClimb(UGrabComponent* Grabber, bool bStartingNewGrab);
	/** 0x1455ca3d0 (0x14550AE20[22284]): climbing onto Other at MyVelocity -> separate (climb chain loops back to this pawn) or tackle (relative
	 *  speed); bLeeching = riding behind a faster player. */
	void ResolveClimbOnPlayer(const FVector& MyVelocity, AVRPawn* Other, bool& bSeparate, FVector& SeparationVector, bool& bTackle, bool& bTackleInitiator,
		FVector& TackleMomentum, bool& bForceRelease, bool& bLeeching) const;
	/** shipping 0x1454E7290[22284]: DisableGrabbingFor(0.25) and SeparationVector * 50 added to PendingImpulse and PushOffMomentum. */
	void ApplyClimbSeparation(AVRPawn* Other, const FVector& SeparationVector);
	/** shipping 0x145504020[22284] (callers UA2HeartCoreComponent 0x145576da0 / 0x1454ba620[22284]): local bHeartCoreProxyVisible (+0x1E68) + renderer proxy
	 *  visibility + Server_SetHeartCoreProxyVisibility, only when the value changes. */
	void SetHeartCoreProxyVisible(bool bVisible);
	FVector ClimbStartVelocity = FVector::ZeroVector;     // shipping +0xE50 (PawnVelocity at BeginClimb; EndClimb within 0.5 s of it uses it)
	FVector ClimbReleaseVelocity = FVector::ZeroVector;   // shipping +0xF68 (push-off velocity of the last EndClimb)
	FVector ClimbReleaseVelocityF80 = FVector::ZeroVector; // shipping +0xF80 (same value, second copy; reader not identified)
	// Climb-fling fatigue (EndClimb): Float1CA8 accumulates |release|; above Float1CAC the next release is damped linearly up to
	// Float1CB8 at Float1CB0. Ctor 0x1454d9044[22284]..0x1454d9062[22284].
	float Float1CAC = 700.f;                              // shipping +0x1CAC
	float Float1CB0 = 1200.f;                             // shipping +0x1CB0
	float Float1CB8 = 0.6f;                               // shipping +0x1CB8

private:
	/** shipping 0x145526ce0 (name inferred): -Velocity.GetSafeNormal() * min(|Velocity|, max(min(*CfgSlidingNormalForceMax, NormalForce),
	 *  *CfgSlidingNormalForceMin) * FrictionStrength * DeltaSeconds). Used by UpdateSoccerChinLowerBody and loop 3 of UpdateHandCollisions. */
	FVector ComputeSlidingFriction(float DeltaSeconds, const FVector& Velocity, float NormalForce, float FrictionStrength) const;
	/** shipping 0x1454E5EB0[22284]: distance of the grabber's hand collision from the grabbable owner's origin, in owner-local space (100 if null). */
	float GetClimbHandLocalDistance(UGrabComponent* Grabber, UGrabbableComponent* Grabbable) const;
	/** shipping 0x145503B30[22284] (0x4e6 bytes): hand scene transforms from the hand collisions; then the entity fragment push UA2PlayerEntity::SetHandWorldTransform 0x145440700[22284]. */
	void UpdateHandTransforms();
	/** shipping 0x14550C890[22284] (0xf04 bytes): widget cursor + interaction follow; the index-socket part uses UA2AnimationSubsystem::GetSocketMatrix (0x1453c7950). */
	void PostMovementUpdate(float DeltaSeconds);
	/** shipping 0x1454E7030[22284]: speed decay between speedDecayStart/End at speedDecayStartRate/EndRate. */
	void ApplySpeedDecay(float DeltaSeconds);

public:
	// 0x145504380[22284] (plain member; name INFERRED): switches the widget interaction (per-hand components and UI hover collision with touch
	// UI, else the single component) on or off. Callers: AA2KioskActor overlap handlers, AArenaModerationPanel::Tick.
	void SetWidgetInteractionEnabled(bool bEnable);

	// ---- non-reflected state read/written by the movement update 0x145507980[22284] (offsets checked against reflection gaps) ----
	FVRControllerState PreviousControllerState;                 // shipping +0x468 (State of the previous update, copied at its end)
	float ClimbGrabOffsetSize = 0.f;                             // shipping +0x590 (compared with |ClimbGrabOffset|; writer not reconstructed)
	float ClimbGrabHandDistance = 0.f;                           // shipping +0x594 (compared with GetClimbHandLocalDistance; writer not reconstructed)
	FWeakWidgetPath LeftTouchWidgetPath;                         // shipping +0x668 (Widgets.Last() checked for SButton on touch release)
	FWeakWidgetPath RightTouchWidgetPath;                        // shipping +0x6C8
	bool bLeftSlideRechargeSoundPlaying = false;                 // shipping +0x988
	bool bRightSlideRechargeSoundPlaying = false;                // shipping +0x989
	float MaxGravitySpeed = 3000.f;                              // shipping +0xBF8 (ctor 3000; gravity is added while velocity along gravity is below it)
	bool bLowerBodyCollidingPrev = false;                        // shipping +0xC20 (bLowerBodyColliding at the previous update)
	bool bByteC21 = false;                                       // shipping +0xC21 (cleared when not colliding; other uses unknown)
	FVector HeadWorldLocationBeforeUpdate = FVector::ZeroVector; // shipping +0xC28
	FQuat HeadRotationDelta = FQuat::Identity;                   // shipping +0xDD0 (new head world quat * old head world quat inverse)
	// UpdateRotation 0x1454FEB70[22284] state (mc helper #50; names inferred). Ctor 0x1454d900a[22284] / 0x1454d9095[22284]..0x1454d90ba[22284]: false, 0, ZeroVector, 0.0.
	bool bTouchReorientActive = false;              // shipping +0x1C8A (TOUCH: set once a hand or the lower body touches; cleared by the early-outs)
	FA2PawnHandReorientState HandReorientStates[2]; // shipping +0x1CC0 (left) / +0x1CE0 (right) (MANUAL_HAND_PUSH, 0x1455559d0)
	double HandReorientRate = 0.0;                  // shipping +0x1D00 (MANUAL_HAND_PUSH: applied angle / DeltaSeconds of the last update)
	// Stuck-hand recovery (0x1454EF050[22284], mc helper #50; names inferred). Ctor 0x1454d7a0d[22284]..0x1454d7b5b[22284]: {0, 0}, 5, {{}, {}}, {0, 0}, 30.
	TArray<int32> HandPushSampleCounts = { 0, 0 };                                       // shipping +0x598
	int32 HandPushSampleWindow = 5;                                                      // shipping +0x5A8
	TArray<TArray<FVector>> HandPushSamples = { TArray<FVector>(), TArray<FVector>() };  // shipping +0x5B0
	TArray<FVector> HandPushSampleSums = { FVector::ZeroVector, FVector::ZeroVector };    // shipping +0x5C0
	float HandPushMinDistance = 30.f;                                                    // shipping +0x5D0
	/** shipping 0x1454EF050[22284] (name inferred): averaged (target - hand collision) offsets; snaps a stuck hand back via headLocal + safe move. */
	void UpdateStuckHandRecovery(int32 Hand, const FTransform& HandTargetTransform, FHitResult& Hit);
	FVector PushOffMomentumSample = FVector::ZeroVector;         // shipping +0xE38
	float PushOffMomentumSampleTimer = 0.f;                      // shipping +0xE68
	float SurfaceContactTimer = 0.f;                             // shipping +0xE70
	FVector ClimbGrabOffset = FVector::ZeroVector;               // shipping +0xF38 (UpdateClimbing 0x1454F6C50[22284]: ComputeGrabOffset translation; other writers not checked)
	FVector Vector1788 = FVector::ZeroVector;                    // shipping +0x1788 (zeroed when a non-conveyor climb is checked; loop-3 solver: last slide velocity)
	double Vector1788Time = -1.0;                                // shipping +0x17A0 (ctor 0x1454d8cfe[22284]: -1.0; World->TimeSeconds when the solver stored Vector1788; name inferred)
	FHitResult LowerBodyHit;                                     // shipping +0x17A8 (Location -> headToFloorDistance, ImpactNormal -> gravity cancel)
	bool bLowerBodyColliding = false;                            // shipping +0x18A0
	bool bInMovementUpdate = false;                              // shipping +0x1BD8 (true while 0x145507980[22284] runs)
	FVector ConstantAcceleration = FVector::ZeroVector;          // shipping +0x1C38 (added to PendingImpulse * dt when non-zero; writer not reconstructed)
	bool bClimbing = false;                                      // shipping +0x1C50 (set by climb begin 0x1454DD820[22284], cleared by climb end 0x1454E7470[22284])
	bool bSkipSmoothQuatTurn = false;                            // shipping +0x1C51 (writer not identified)
	float Float1CA8 = 0.f;                                       // shipping +0x1CA8 (ctor 0; decays by Float1CBC * dt, clamped to [0, Float1CB4])
	float Float1CB4 = 1500.f;                                    // shipping +0x1CB4 (ctor 1500)
	float Float1CBC = 550.f;                                     // shipping +0x1CBC (ctor 550 at 0x1454d906c[22284], a qword store that also zeroes +0x1CC0)
	float WorldTimeRequestInterval = 1.5f;  // shipping +0xD58 (ctor 1.5; BeginPlay loops RequestWorldTime at this rate when > 0)
	FA2PawnHandContactState HandContacts[2];  // shipping +0x1288 (left) / +0x1508 (right)
	FA2PawnHandAuxState HandAux[2];           // shipping +0x18D0 (left) / +0x1968 (right); FloatHistory at +0x1928 / +0x19C0
	FA2PawnHandSurfaceState HandSurfaceStates[2]; // shipping +0x1AE8 (left) / +0x1B0C (right) (BuildHandSurfaceStates 0x14550C530[22284])
	bool bHandSurfaceStatesBuilt = false;     // shipping +0x1B30 (ctor 0; set by 0x14550C530[22284])
	// Friction climb (0x1454DC060[22284], mc helper #54; names inferred). Ctor 0x1454da2a6[22284] / 0x1454da2ba[22284]: -1, -1; +0x1B31 = r13b (0) at 0x1454d8e57[22284].
	bool bFrictionClimbing = false;           // shipping +0x1B31 (set while both hands hold a friction-climb contact)
	float FrictionClimbTimer = -1.f;          // shipping +0xD10 (counts down from FrictionClimbTimeLimitStrong + ..Weakening; -1 = unlimited)
	float FrictionClimbSlipTimer = -1.f;      // shipping +0xD18 (FrictionClimbSlipDuration after the timer ran out; no friction climb while > 0)
	/** shipping 0x1454DC060[22284] (0x2e8 bytes, name inferred; 1 caller UpdateHandCollisions): two-hand friction climb raises both hands' FrictionStrength. */
	void UpdateFrictionClimb(float DeltaSeconds);
	/** shipping 0x1454DCEE0[22284] (0x6d9 bytes, name inferred; 1 caller: loop-3 solver of UpdateHandCollisions): scales FrictionStrength by the
	 *  angles of the hand's move (since it touched down) against the slide direction and the contact normal. DeltaSeconds (xmm1) is unread. */
	float ComputeSurfaceFrictionStrength(float DeltaSeconds, float FrictionStrength, int32 Hand);
	/** shipping 0x1454FC780[22284] (0x62f bytes, name inferred; 1 caller: loop 3 of UpdateHandCollisions): per-hand contact haptics (impact from
	 *  the correction speed, Perlin surface texture from the hand speed), tail call PlayControllerHaptics 0x145579390. */
	void UpdateHandContactHaptics(int32 Hand, float CorrectionSpeed, float HandSpeed);
	/** shipping 0x1454DC350[22284] (0xb8c bytes, name inferred; 1 caller: loop 3 of UpdateHandCollisions when *CfgEnablePalmStop): palm against
	 *  the contact -> high-friction hand surface state (FrictionStrength / NoSlideImpactAngle / bGrabFriction / Byte0C). */
	void UpdatePalmStop(int32 Hand, const FTransform& HandTargetTransform, float DeltaSeconds);
	/** shipping 0x1454DFEA0[22284] (0x849 bytes, name inferred; called only by 0x1454DC350[22284]): 0..1 palm-stop factor for one surface normal. */
	float ComputePalmStopFactor(const FVector& Velocity, const FVector& PalmDir, const FVector& SurfaceNormal, float MinPalmAngle, float MaxSlideAngle);
	float SoccerChinLowerBodyMaxSpeed = 400.f;  // shipping +0x1AD0 (ctor 0x1454d8e1b[22284]; name inferred: speed below which 0x1454EE540[22284] applies floor friction)
	float SoccerChinLowerBodyFriction = 500.f;  // shipping +0x1AD4 (ctor 0x1454d8e25[22284]; name inferred: friction strength passed to 0x145526ce0)
	FA2PawnVelocitySampler VelocitySampler720; // shipping +0x720 (rootCollision location, sampled in 0x1454F7FC0[22284] after the root move)
	FA2PawnVelocitySampler VelocitySampler760; // shipping +0x760 (its own last position + actor-rotated ControllerHeadDelta)
	// Three per-hand sampler pairs at +0x7A0 (ctor 0x1454d7bdd[22284]: r15 = this + 0x7A0; loop 0x1454d9cb0[22284] inits +0x80, +0x00, +0x100 per hand).
	FA2PawnVelocitySampler HandRelativeVelocitySamplers[2]; // shipping +0x7A0 / +0x7E0 (LeftHandLocal / RightHandLocal relative location)
	FA2PawnVelocitySampler HandWorldVelocitySamplers[2];    // shipping +0x820 / +0x860 (LeftHandLocal / RightHandLocal world location)
	FA2PawnVelocitySampler HandPalmVelocitySamplers[2];     // shipping +0x8A0 / +0x8E0 (palm points, PostHandCollisionUpdate 0x1455b0cd0)
	int32 HandSideAssistAngle = 20;           // shipping +0xED0 (ctor 20; degrees, TrySideHandAssist directions)
	float HandSideAssistTraceDistance = 18.f; // shipping +0xED4 (ctor 18.0)
	float HandSideAssistSpeed = 300.f;        // shipping +0xED8 (ctor 300.0)
	FVector ClimbVectorF50 = FVector::ZeroVector; // shipping +0xF50 (written by climb begin/end; ComputePushOffVelocity reads IsNearlyZero)
	FVector ClimbPointPrevious = FVector::ZeroVector; // shipping +0xF98 (grabber HandScene location at the end of UpdateClimbing 0x1454F6C50[22284])
	double LeftClimbTime = 0.0;  // shipping +0x1C98 (World->TimeSeconds while the left grabber climbs; name inferred)
	double RightClimbTime = 0.0; // shipping +0x1CA0 (World->TimeSeconds while the right grabber climbs; name inferred)
	float ClimbReleaseGraceTime = 0.45f; // shipping +0x1C94 (ctor 0x1454d9025[22284]: 0.45; loop 3 of 0x1454F7FC0[22284] skips the hand push-off this long after a climb; name inferred)
	uint64 Qword1AC0 = 0;                     // shipping +0x1AC0 (zeroed by ResetHandCollisions; reader not identified)
	uint64 Qword1AC8 = 0;                     // shipping +0x1AC8 (zeroed by ResetHandCollisions; reader not identified)

	// Thruster / boost tuning written by PlayerConfigNetVarsChanged (names inferred from usage; values come from UA2Config)
	float MaxThrusterSpeed = 0.f;           // shipping +0x9A0 (UA2Config "maxThrusterSpeed", copied in the ctor)
	float SmallThrusterBeginStrength = 0.f; // shipping +0x9B0 (copied to originalSmallThrusterBeginStrength)
	float SmallThrusterEndStrength = 0.f;   // shipping +0x9B8 (UA2Config "smallThrusterEndStrength", copied in the ctor)
	float SmallThrusterDeAccelAngleStartCos = 0.f; // shipping +0x9BC (cos of UA2Config "smallThrusterDeAccelAngleStart" degrees)
	float BrakeStrength = 0.f;              // shipping +0x9EC (UA2Config "brakeStrength", copied in the ctor)
	float PreviousBrakeStrength = 0.f;      // shipping +0xA00 (ctor 700; PlayerConfigNetVarsChanged saves +0x9EC here before refreshing it)
	int32 GrabBoostChargesRemaining = 0;    // shipping +0xAC8 (reset to grabBoostMaxCharges in BeginPlay)
	// Grab boost / charge boost state (mc helper #43; names inferred from UpdateGrabBoost 0x1454F7710[22284] / UpdateBigBooster 0x1454F6150[22284];
	// ctor defaults not checked yet: see the ctor note at 0x14559ee10).
	bool bGrabBoostActive = false;          // shipping +0xAEC (armed by a grip while charges remain; cleared after the release check)
	bool bGrabBoostLeftHand = false;        // shipping +0xB08 (hand that armed the grab boost)
	FVector GrabBoostStartHandLocation = FVector::ZeroVector; // shipping +0xB18 (fragment hand location when armed; no reader found in 0x1454F7710[22284])
	bool bGrabBoostHapticLeftHand = false;  // shipping +0xB48 (hand of the last boost; drives the decaying haptic)
	float GrabBoostImpulseStrength = 0.f;   // shipping +0xB4C (|boost impulse|, drained by grabBoostDrainImpulsedStrengthRate per second)
	bool bChargeBoostCharging = false;      // shipping +0xFB0 (charge boost held; released -> ApplyChargedImpulse)
	bool bEnableBrake = false;              // shipping +0xAB8 (UA2Config "enableBrake", copied in the ctor; forced true by debug movement)
	bool bDebugBoostEnabled = false;        // shipping +0xC41 (ReEnableDebugBoost / TurnOffAndDisableDebugBoost)
	TArray<float> SlideRechargeTimers;      // shipping +0xC48 (two zero entries added in BeginPlay; [0]/[1] = left/right slide time, read in 0x145507980[22284])
	const bool* CfgSpeedLines = nullptr;    // shipping +0xBA0 (UA2Config "speedLines"; gates the speed-lines VFX register/unregister)
	int32 RollbackInputOffset = 0;      // shipping +0xD1C (config rollbackInputOffset: frames added to each ball-sim input CommandFrame)
	float MaxPawnSpeed = -1.f;              // shipping +0xD78 (SetVelocity clamp; < 0 means no limit)
	float DefaultFloatAC0 = 1.f;            // shipping +0xABC (ctor 1.0 at 0x1454d8175[22284]; restored into FloatAC0 by SetFloatAC0 when the value is < 0)
	float FloatAC0 = 1.f;                   // shipping +0xAC0 (ctor 1.0; only SetFloatAC0 writes it; no float reader found in 0x1452e0000[22284]..0x145780000[22284])
	float DefaultMaxGravitySpeed = 3000.f;  // shipping +0xBFC (ctor 3000 at 0x1454d843b[22284]; restored into MaxGravitySpeed by SetMaxGravitySpeed)

	// Tuning setters (mc helper #34; names inferred, non-reflected). Value >= 0 sets the member, value < 0 restores its default.
	// Callers: the UA2PlayerEntity grab-chain debuff apply 0x145362330[22284] (disc values) / remove 0x14540eb60 (-1.0f); ADiscEntity
	// OnGrabbedCallback 0x145406110 / OnReleasedCallback 0x145407e90 inline the same two sequences.
	void SetMaxPawnSpeed(float NewMaxPawnSpeed);           // shipping 0x1455c6570 (stores first, then ClampPawnSpeed when >= 0)
	void SetBrakeStrength(float NewBrakeStrength);         // shipping 0x1455c4bf0 (< 0: PreviousBrakeStrength +0xA00)
	void SetSmallThrusterBeginStrength(float NewStrength); // shipping 0x1455c6850 (< 0: originalSmallThrusterBeginStrength +0x9B4)
	void SetFloatAC0(float NewValue);                      // shipping 0x1455c67f0 (< 0: DefaultFloatAC0 +0xABC)
	void SetMaxGravitySpeed(float NewMaxGravitySpeed);     // shipping 0x1455c6830 (< 0: DefaultMaxGravitySpeed +0xBFC)
	/** shipping 0x1455a9c60 (name inferred): if |PawnVelocity + PendingImpulse| > MaxSpeed, PendingImpulse absorbs the excess. */
	void ClampPawnSpeed(float MaxSpeed);
	bool bEnableThrusters = false;          // shipping +0x1C89 (UA2Config "enableThrusters" copied in the ctor; AGravitySphereActor overrides it per zone)
	bool bSlidingAllowed = true;            // shipping +0x1C88 (ctor true; AGravitySphereActor writes !DisableSlidingOutsideArenaZones)
	FTimerHandle SettingsWriteTimer;        // shipping +0x1D20 (CL 31419; +0x1ED0 in CL 22284)
	FTimerHandle InventoryWriteTimer;       // shipping +0x2068
	bool bInventoryLoadRequested = false;   // shipping +0x2070
	bool bSettingsAndSafetyLoadRequested = false; // shipping +0x1ED8 (ctor 0 at 0x1454d9285[22284]; set by ClientReadSettingsAndSafetyPersistentData)
	/** shipping 0x1454e2000[22284] (0xfb bytes; name from its UE_LOG, VRPawn.cpp:11288): one-shot settings-and-safety load request on
	 *  UA2PersistenceSubsystem. Called by AVRPlayerController::OnLoginFlowComplete. */
	void ClientReadSettingsAndSafetyPersistentData();
	// persistence load results (bound by ClientReadSettingsAndSafetyPersistentData / Tick on UA2PersistenceSubsystem's native delegates;
	// names from their UE_LOG records, VRPawn.cpp:11230-11949)
	void ClientPersistenceSubsystemOnLoadSettingsAndSafety(FString UserId, FString KeyName, FString JsonData); // shipping 0x1454e1bf0[22284]
	void ClientPersistenceSubsystemOnLoadSettingsAndSafetyFailed(FString UserId, uint8 Code, const FString& KeyName);        // shipping 0x1454e1ed0[22284]
	void ClientPersistenceSubsystemOnLoadInventory(FString UserId, FString KeyName, FString JsonData);          // shipping 0x1454e18f0[22284]
	void ClientPersistenceSubsystemOnLoadInventoryFailed(FString UserId, uint8 Code, const FString& KeyName);                 // shipping 0x1454e1ac0[22284]
	FDelegateHandle DisplayNameChangedHandle; // shipping +0x1BD0 (OnProperLocalBegin: UA2AuthSubsystem::OnDisplayNameChanged -> Server_SetPlayerName)
	/** shipping 0x1455b9e40: local-player setup (display name, inventory/settings load, quest component, loading screen, HMD reset, dashboard login). */
	void OnProperLocalBegin();
	// Server-only settings & safety store (Server_RegisterPawnForSettingsAndSafety / Server_Read.. / Server_Write..), keyed by MothershipId.
	bool bServerOnlySettingsLoadBound = false;  // shipping +0x1C30 (Server_ReadServerOnlySettingsAndSafetyPersistentData binds once)
	FCriticalSection ServerOnlySettingsLock;    // shipping +0x1C38
	TMap<FString, FA2ServerOnlySettingsAndSafetyPlayerEntry> ServerOnlySettingsByMothershipId; // shipping +0x1C60
	FDelegateHandle ServerOnlySettingsLoadSucceededHandle; // shipping +0x1CB0
	FDelegateHandle ServerOnlySettingsLoadFailedHandle;    // shipping +0x1CB8
	FDelegateHandle SettingsLoadSucceededHandle; // shipping +0x1EC0
	FDelegateHandle SettingsLoadFailedHandle;    // shipping +0x1EC8
	FDelegateHandle InventoryLoadSucceededHandle; // shipping +0x2058
	FDelegateHandle InventoryLoadFailedHandle;    // shipping +0x2060
	bool bInventoryLoaded = false;          // shipping +0x2071
	bool bItemSlotsDirty = false;           // shipping +0x193A (CL 31419; +0x2072 in CL 22284; set when ItemSlots changes)
	bool bInventoryPersistenceEnabled = false; // shipping +0x2073

	double ServerTimeOffset = 0.0;                    // shipping +0xD60 (server world time = local TimeSeconds + offset)
	FVector HeadLocation = FVector::ZeroVector;       // shipping +0xDB8
	FVector PawnVelocity = FVector::ZeroVector;       // shipping +0xDF0
	FVector PendingImpulse = FVector::ZeroVector;     // shipping +0xBE8 in CL 31419 (AddImpulse 0x1455a4ae0, ResetImpulse 0x1455c2500)
	FVector PushOffMomentum = FVector::ZeroVector;    // shipping +0xE20
	float PushOffTimer = 0.f;                         // shipping +0xE6C
	TArray<double> RoundTripSamples;                  // shipping +0xD68 (Client_UpdateWorldTime samples)
	const bool* CfgStunOnTackle = nullptr;            // shipping +0xEA8 (UA2Config "stunOnTackle"; DoTackle force-release gate)
	const bool* CfgDiscInteractionDebug = nullptr;    // shipping +0xC08 (pointer into UA2Config value storage, offset global 0x149C54EB0[22284]; gates Multicast_DiscInteractionEvent)
	// UA2Config value pointers set in the ctor (key names resolved offline from the offset globals; see AVRPawn.cpp GetPawnConfigValue)
	const float* CfgMaxBigBoosterSpeed = nullptr; // shipping +0x9A8 (UA2Config "maxBigBoosterSpeed")
	const float* CfgSmallThrusterDeAccelMaxStrength = nullptr; // shipping +0x9C0 (UA2Config "smallThrusterDeAccelMaxStrength")
	const float* CfgSmallThrusterBeginSpeedFalloff = nullptr; // shipping +0x9C8 (UA2Config "smallThrusterBeginSpeedFalloff")
	const float* CfgSmallThrusterEndSpeedFalloff = nullptr; // shipping +0x9D0 (UA2Config "smallThrusterEndSpeedFalloff")
	const float* CfgBigBoosterStrength = nullptr; // shipping +0x9D8 (UA2Config "bigBoosterStrength")
	const float* CfgChargeBoostStrength = nullptr; // shipping +0x9E0 (UA2Config "chargeBoostStrength")
	const float* CfgHighSpeedBrakeStrength = nullptr; // shipping +0x9F0 (UA2Config "highSpeedBrakeStrength")
	const float* CfgBrakeHighSpeedThreshold = nullptr; // shipping +0x9F8 (UA2Config "brakeHighSpeedThreshold")
	const bool* CfgPushOffAlwaysAdds = nullptr; // shipping +0xA08 (UA2Config "pushOffAlwaysAdds")
	const bool* CfgPushOffMomentumProjects = nullptr; // shipping +0xA10 (UA2Config "pushOffMomentumProjects")
	const float* CfgHeadBounceRestitution = nullptr; // shipping +0xA50 (UA2Config "headBounceRestitution")
	const float* CfgHeadBounceFriction = nullptr; // shipping +0xA58 (UA2Config "headBounceFriction")
	const float* CfgPushOffWindowInSecs = nullptr; // shipping +0xA68 (UA2Config "pushOffWindowInSecs")
	const float* CfgInitialPushOffMaxSpeedDelta = nullptr; // shipping +0xA70 (UA2Config "initialPushOffMaxSpeedDelta")
	const bool* CfgEnableChargeBoost = nullptr; // shipping +0xA78 (UA2Config "enableChargeBoost")
	const float* CfgChargeBoostStunnerDuration = nullptr; // shipping +0xA80 (UA2Config "chargeBoostStunnerDuration")
	const bool* CfgEnableThrustersCausesDeAccel = nullptr; // shipping +0xA88 (UA2Config "enableThrustersCausesDeAccel")
	const bool* CfgEnableThrustersCancelGravity = nullptr; // shipping +0xA90 (UA2Config "enableThrustersCancelGravity")
	const bool* CfgEnableUpDirThrustersCancelGravity = nullptr; // shipping +0xA98 (UA2Config "enableUpDirThrustersCancelGravity")
	const bool* CfgEnableThrustersFixedVerticalAccel = nullptr; // shipping +0xAA0 (UA2Config "enableThrustersFixedVerticalAccel")
	const bool* CfgEnableBoost = nullptr; // shipping +0xAB0 (UA2Config "enableBoost")
	const bool* CfgEnableHockeyStop = nullptr; // shipping +0xB60 (UA2Config "enableHockeyStop")
	const bool* CfgEnablePalmStop = nullptr; // shipping +0xB68 (UA2Config "enablePalmStop")
	const bool* CfgEnablePalmCollisionOffset = nullptr; // shipping +0xB70 (UA2Config "enablePalmCollisionOffset")
	const bool* CfgPalmStopActivatesOnPaddle = nullptr; // shipping +0xB78 (UA2Config "palmStopActivatesOnPaddle")
	const bool* CfgEnableEasyPaddleSpeedGain = nullptr; // shipping +0xB80 (UA2Config "enableEasyPaddleSpeedGain")
	const bool* CfgGrabIncreasesFriction = nullptr; // shipping +0xB88 (UA2Config "grabIncreasesFriction")
	const bool* CfgEnableMagnetHands = nullptr; // shipping +0xB90 (UA2Config "enableMagnetHands")
	const bool* CfgSlidingRechargesBoost = nullptr; // shipping +0xB98 (UA2Config "slidingRechargesBoost")
	const bool* CfgPushOffRechargesBoost = nullptr; // shipping +0xBA8 (UA2Config "pushOffRechargesBoost")
	const float* CfgPushOffRechargeBoostRate = nullptr; // shipping +0xBB0 (UA2Config "pushOffRechargeBoostRate")
	const bool* CfgDoTackleballSpeedDecay = nullptr; // shipping +0xBB8 (UA2Config "doTackleballSpeedDecay")
	const bool* CfgDoSpeedDecay = nullptr; // shipping +0xBC0 (UA2Config "doSpeedDecay")
	const bool* CfgSlidingPreventsDecay = nullptr; // shipping +0xBC8 (UA2Config "slidingPreventsDecay")
	const float* CfgTimeToStartDecay = nullptr; // shipping +0xBD0 (UA2Config "timeToStartDecay")
	const float* CfgSpeedDecayStart = nullptr; // shipping +0xBD8 (UA2Config "speedDecayStart")
	const float* CfgSpeedDecayEnd = nullptr; // shipping +0xBE0 (UA2Config "speedDecayEnd")
	const float* CfgSpeedDecayStartRate = nullptr; // shipping +0xBE8 (UA2Config "speedDecayStartRate")
	const float* CfgSpeedDecayEndRate = nullptr; // shipping +0xBF0 (UA2Config "speedDecayEndRate")
	const bool* CfgBigBoosterOnHand = nullptr; // shipping +0xC00 (UA2Config "bigBoosterOnHand")
	const bool* CfgClientPredictedHits = nullptr; // shipping +0xC10 (UA2Config "clientPredictedHits")
	const float* CfgBigChinDistance = nullptr; // shipping +0xC18 (UA2Config "bigChinDistance")
	const bool* CfgEnableStaticGrabbing = nullptr; // shipping +0xC68 (UA2Config "enableStaticGrabbing")
	const bool* CfgEnableEdgeOnlyStaticGrabbing = nullptr; // shipping +0xC70 (UA2Config "enableEdgeOnlyStaticGrabbing")
	const bool* CfgEnablePunch = nullptr; // shipping +0xC78 (UA2Config "enablePunch")
	const bool* CfgEnableHandPropBounce = nullptr; // shipping +0xC80 (UA2Config "enableHandPropBounce")
	const bool* CfgMagnetBallUsesGrip = nullptr; // shipping +0xC88 (UA2Config "magnetBallUsesGrip")
	const bool* CfgCanHold = nullptr; // shipping +0xC90 (UA2Config "canHold")
	const bool* CfgEnableMagnetBall = nullptr; // shipping +0xC98 (UA2Config "enableMagnetBall")
	const float* CfgMagnetBallStrength = nullptr; // shipping +0xCA0 (UA2Config "magnetBallStrength")
	const bool* CfgEnableBallControlHandling = nullptr; // shipping +0xCA8 (UA2Config "enableBallControlHandling")
	const bool* CfgEnableBallPaddleHandling = nullptr; // shipping +0xCB0 (UA2Config "enableBallPaddleHandling")
	const bool* CfgEnableBallPhysicsHandling = nullptr; // shipping +0xCB8 (UA2Config "enableBallPhysicsHandling")
	const bool* CfgEnableBallDragAfterHit = nullptr; // shipping +0xCC0 (UA2Config "enableBallDragAfterHit")
	const bool* CfgEnableBallDragAlwaysOn = nullptr; // shipping +0xCC8 (UA2Config "enableBallDragAlwaysOn")
	const bool* CfgEnableBallDragSpinBounces = nullptr; // shipping +0xCD0 (UA2Config "enableBallDragSpinBounces")
	const bool* CfgCanMagnetHandStopAnySurface = nullptr; // shipping +0xCE8 (UA2Config "canMagnetHandStopAnySurface")
	const bool* CfgCanTackleInitiator = nullptr; // shipping +0xCF0 (UA2Config "canTackleInitiator")
	const bool* CfgEnableLaserPointers = nullptr; // shipping +0xD28 (UA2Config "enableLaserPointers")
	const float* CfgPushOffMomentumGainCooldown = nullptr; // shipping +0xE78 (UA2Config "pushOffMomentumGainCooldown")
	const float* CfgPushOffMomentumBounce = nullptr; // shipping +0xE80 (UA2Config "pushOffMomentumBounce")
	const bool* CfgSlideOnlyChecksImpactAngle = nullptr; // shipping +0xE90 (UA2Config "slideOnlyChecksImpactAngle")
	const bool* CfgTransferMomentumOnGrab = nullptr; // shipping +0xE98 (UA2Config "transferMomentumOnGrab")
	const float* CfgTransferMomentumStrength = nullptr; // shipping +0xEA0 (UA2Config "transferMomentumStrength")
	const bool* CfgStunSelfOnTackle = nullptr; // shipping +0xEB0 (UA2Config "stunSelfOnTackle")
	const bool* CfgTackleEnemyTeamOnly = nullptr; // shipping +0xEB8 (UA2Config "tackleEnemyTeamOnly")
	const float* CfgTackleMinSpeed = nullptr; // shipping +0xEC0 (UA2Config "tackleMinSpeed")
	const float* CfgTackleMinDropSpeed = nullptr; // shipping +0xEC8 (UA2Config "tackleMinDropSpeed")
	const float* CfgMinVelForSlide = nullptr; // shipping +0x11E0 (UA2Config "minVelForSlide")
	const float* CfgHandsNoSlideImpactAngle = nullptr; // shipping +0x11E8 (UA2Config "handsNoSlideImpactAngle")
	const float* CfgSlidingNormalForceMin = nullptr; // shipping +0x11F0 (UA2Config "slidingNormalForceMin")
	const float* CfgSlidingNormalForceMax = nullptr; // shipping +0x11F8 (UA2Config "slidingNormalForceMax")
	const float* CfgSlidingFrictionStrength = nullptr; // shipping +0x1200 (UA2Config "slidingFrictionStrength")
	const float* CfgTackleDisableGrabTime = nullptr; // shipping +0x1C68 (UA2Config "tackleDisableGrabTime")
	// CL 31419 config pointers (ctor 0x14559ee10)
	const bool* CfgShouldClampSpeedOnGrabbed = nullptr; // shipping +0xA60 (UA2Config "shouldClampSpeedOnGrabbed")
	const float* CfgClampSpeedOnGrabbed = nullptr; // shipping +0xA68 (UA2Config "clampSpeedOnGrabbed")
	const bool* CfgLeechAlsoTackles = nullptr; // shipping +0xC98 (UA2Config "leechAlsoTackles")
	const float* CfgTackleBehindLeechAngle = nullptr; // shipping +0xCA8 (UA2Config "tackleBehindLeechAngle")
	const float* CfgTackleMinLeechSpeed = nullptr; // shipping +0xCB0 (UA2Config "tackleMinLeechSpeed")
	const float* CfgTackleDisableBallCollisionMinTime = nullptr; // shipping +0x1800
	const float* CfgTackleDisableBallCollisionMaxTime = nullptr; // shipping +0x1808
	const float* CfgTackleDisableBallCollisionMinSpeedThreshold = nullptr; // shipping +0x1810
	const float* CfgTackleDisableBallCollisionMaxSpeedThreshold = nullptr; // shipping +0x1818
	const float* CfgTackleDisableBallCollisionTimeThreshold = nullptr; // shipping +0x1820
	const float* CfgTackleDisableBallCollisionTacklerMinSpeedThreshold = nullptr; // shipping +0x1828
	const float* CfgTackleAnchorTackleSpeed = nullptr; // shipping +0x1C70 (UA2Config "tackleAnchorTackleSpeed")

	FOnPawnArenaSlotEvent OnPlayerEnteredArenaNative; // shipping +0x1250
	FOnPawnArenaSlotEvent OnPlayerLeftArenaNative;    // shipping +0x1268

	// Left/RightGrabResetVector (+0x1490/+0x1710) and bLeft/bRightGrabResetPending (+0x14A8/+0x1728) are now
	// HandContacts[i].GrabResetVector / .bGrabResetPending (pawn helper #10).

	bool bSkipNetVarsSubscriptions = false;    // shipping +0x1280 (meaning unknown; skips the NetVars config subscription)
	FNetVarSubscriptionHandle PlayerConfigSubscription; // shipping +0xEE0 (config.player -> PlayerConfigNetVarsChanged; released in EndPlay)
	FNetVarSubscriptionHandle SpawnPointSubscription;   // shipping +0xF00 (config.spawnPointSettings -> HandleSpawnPointOverride; locally controlled only)
	double TargetRollbackRemainingTime = 0.022; // shipping +0x1B48 (Client_ReportRollbackAvgWorstRemainingTime target)
	double MaxBufferedBallSimInputs = 3.0;     // shipping +0x1B50 (GenerateBallSimInput keeps at most this many inputs in BallSimInputBuffer)
	TArray<FBallSimPlayerInputs> BallSimInputBuffer; // shipping +0xC58 (unacknowledged inputs resent by Server_SubmitInputs)
	int32 RollbackReportMinSamples = 15;       // shipping +0x1B58
	float RollbackSampleDelay = 0.25f;         // shipping +0x1B5C (Server_SubmitInputs records samples once RollbackReportTimer reaches it)
	float RollbackReportInterval = 1.5f;       // shipping +0x1B60
	TArray<float> RollbackRemainingTimeSamples; // shipping +0x1B68 (filled by Server_SubmitInputs)
	float RollbackReportTimer = 0.f;           // shipping +0x1B78
	int32 SubmittedInputsThisSecond = 0;       // shipping +0x1B7C
	float SubmittedInputsTimer = 0.f;          // shipping +0x1B80
	int8 LastMissedInputs = -1;                // shipping +0x1B84
	int8 LastMissedInputsCaughtInBuffer = -1;  // shipping +0x1B85
	float AverageRoundTripTime = 0.f;          // shipping +0x1B90
	float VerifiedTimerStartTime = 0.f; // shipping +0x1C54
	float VerifiedTimerEndTime = 0.f;   // shipping +0x1C58
	float QueueTimerStartTime = 0.f;    // shipping +0x1C5C
	float QueueTimerEndTime = 0.f;      // shipping +0x1C60
	float GrabDisabledTimer = 0.f;      // shipping +0x1C78
	float RegrabCooldown = 0.f;         // shipping +0x1C7C
	float RegrabCooldownDefault = 1.75f; // shipping +0x1C80
	bool bVerifiedTimerActive = false;  // shipping +0x1C84
	bool bQueueTimerActive = false;     // shipping +0x1C85
	bool bArenaSignUpAlertReceived = false; // shipping +0x1C86
	int8 LastTackleGeneration = 0;      // shipping +0x1C87

	int8 CurrentTeamIndex = -1;         // shipping +0x1D78
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateServerOnlySettingsAndSafetyFromClient(const FA2SettingsAndSafetyPlayerEntry& UpdatedEntry); // thunk 0x1453b0a20
	UFUNCTION(BlueprintCallable, Category="A2")
	void WriteServerOnlySettingsAndSafetyPersistentDataThrottledFromClient(); // thunk 0x1453b0ac0

	// CL 31419 non-reflected state (shipping offsets; ctor 0x14559ee10)
	/** NetConfig bool the ctor caches (value block + offset global 0x149D714D0; key name not identified, D-31419-CONFIG): when set,
	 *  movement state is mirrored into RollbackPlayerComponent (AddImpulse 0x1455a4ae0, MakeHandsSlipperyFor 0x1455b84b0, 0x1455c66d0).
	 *  Null here (the UA2Config shim has no such key), which takes the non-rollback path. */
	const bool* CfgUseRollbackPlayer = nullptr; // shipping +0xF28
	float HandsSlipperyTimer = 0.f;             // shipping +0x1840 (MakeHandsSlipperyFor keeps the max)
	bool bQuestDataInitialized = false;         // shipping +0x193C (name INFERRED; OneTimeSetQuestDataInitialized 0x1455bb260; ctor 0)
	FTimerHandle CosmeticWriteTimer;            // shipping +0x1AE8 (ClientWriteCosmeticPersistentDataThrottled)
	FTimerHandle TryMuteForOtherPawnsTimer;     // shipping +0x1E10 (StartTryMuteForOtherPawnsLoop)
	// Server_SendDeviceMetrics / Server_SendNetMetrics storage (names INFERRED; readers not identified)
	FString DeviceMetricsOSVersion;             // shipping +0x1E18
	FString DeviceMetricsDeviceType;            // shipping +0x1E28
	uint32 NetMetricsSlowFrames = 0;            // shipping +0x1E38
	float NetMetricsAverageFPS = 0.f;           // shipping +0x1E3C
	float NetMetricsPacketLossIn = 0.f;         // shipping +0x1E40
	float NetMetricsPacketLossOut = 0.f;        // shipping +0x1E44
	uint32 NetMetricsBandwidthIn = 0;           // shipping +0x1E48
	uint32 NetMetricsBandwidthOut = 0;          // shipping +0x1E4C
	uint32 NetMetricsJitterMS = 0;              // shipping +0x1E50
	int32 NetMetricsSampleCount = 0;            // shipping +0x1E54
	uint32 NetMetricsFrameCount = 0;            // shipping +0x1E58 (UpdateNetMetrics 0x1455ce2d0; cleared with +0x1E5C as one qword)
	float NetMetricsElapsedSeconds = 0.f;       // shipping +0x1E5C
	float PersonalBubbleOverlap = 1.0f;         // shipping +0x1D44 (name INFERRED; ctor 1.0; IsOverlappingAnyPersonalBubble tests [0, 1))
	/** shipping 0x1455a6280 (name from its log context "AVRPawn::ApplySettingsAndSafetyData"). */
	void ApplySettingsAndSafetyData();
	/** shipping 0x1455ae4d0 (name INFERRED; callers Server_ForceDeathFromClient_Implementation, TakeAnyDamageOnServer at 0 health):
	 *  clears RespawnTimer; on authority with an AA2GameModeBase, unfreezes, restores Health and Client_TeleportTo's the active spawn
	 *  checkpoint (else the first APlayerStart, else the origin). */
	void Respawn();
	/** shipping 0x1455cfea0 (name from its log context, VRPawn.cpp 7660/7667): SaveData(0, KeyName, JsonData) on the persistence subsystem. */
	void WriteToPersistenceFromClient(const FString& KeyName, const FString& JsonData);
	/** shipping 0x1455cfc70 (name INFERRED): timer callback of WriteServerOnlySettingsAndSafetyPersistentDataThrottledFromClient. */
	void SendServerOnlySettingsAndSafetyToServer();
	FTimerHandle ServerOnlySettingsWriteTimer;  // shipping +0x1C28
	/** shipping 0x1455a4d90 (name from its log context, VRPawn.cpp 7713/7723): adds or refreshes the client-visible entry for AddedController's pawn. */
	void AddSingleClientVersionOfServerOnlySettingsAndSafetyDataFromServer(AVRPlayerController* AddedController);
	/** shipping 0x1455bf6b0 (name from its log context, VRPawn.cpp 8031): rebuilds ClientVersionOfServerOnlySettingsAndSafetyData from the
	 *  server-only map (AAxGameState players, moderation subsystem 0x145497e30). */
	void RebuildClientVersionOfServerOnlySettingsAndSafetyDataFromServer();
	FTimerHandle RespawnTimer;                  // shipping +0x1B10 (cleared by Respawn; setter not identified)
	/** shipping 0x1455bb440 / 0x1455bb7a0: server-only settings load handlers bound by Server_ReadServerOnlySettingsAndSafetyPersistentData. */
	void PersistenceSubsystemOnLoadServerOnlySettingsAndSafety(FString UserId, FString KeyName, FString JsonData);
	void PersistenceSubsystemOnLoadServerOnlySettingsAndSafetyFailed(FString UserId, uint8 Code, const FString& KeyName);
	/** shipping 0x1455aad90 (name from its log context): writes CosmeticDataOutsideInventorySystem under "player_cosmetics". */
	void ClientWriteCosmeticPersistentData();
	/** shipping 0x1455cdff0 (name INFERRED): MutePawnForMe for every bMuteDirty entry; clears TryMuteForOtherPawnsTimer when none. */
	void TryMuteForOtherPawns();
	/** shipping 0x1455ae850 (name INFERRED; caller ACTFBall::RefreshFlag): SetLocalGrabbingDisabled on the body, shoulder and regrab
	 *  grabbables (+0x19D0, +0x19E0, +0x19C0), each null-checked. */
	void SetRegrabLocalGrabbingDisabled(bool bDisabled);
};
