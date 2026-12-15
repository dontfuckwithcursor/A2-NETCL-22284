// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "SandboxEngineTypes.h"
#include "UA2CosmeticInterface.h"
#include "UA2LODChild.h"
#include "ULuauPlugin.h"
#include "UObject/NoExportTypes.h"
#include "APlayerRenderer.generated.h"

class AVRPawn;
class UA2AnimationSubsystem;
class UA2AutoAttachStaticMeshComponent;
class UA2BatchableStaticMeshComponent;
class UA2CosmeticLoadout;
class UA2EntityRenderer;
class UA2LODComponent;
class UA2SoundComponent;
class UASimpleTimelineComponent;
class UAkAudioEvent;
class UAkRtpc;
class UAxTextRenderComponent;
class UHUDCanvas;
class ULuauVM;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class USceneComponent;
class USkeletalMesh;
class USkinnedAsset;
class UStaticMesh;
class UStaticMeshComponent;
class UTeamColors;
class UWidgetComponent;
class UWorld;

// shipping size 0xD80
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API APlayerRenderer : public AActor, public ILuauPlugin, public IA2LODChild, public IA2CosmeticInterface
{
	GENERATED_BODY()
public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FPlayerRendererDelegate, bool, SkinnedAssetValid);
	UPROPERTY(Instanced)
	TObjectPtr<USceneComponent> rootSceneComponent; // 0x02C0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2EntityRenderer> entityRenderer; // 0x02C8
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2BatchableStaticMeshComponent> RightRoller; // 0x02D0
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2BatchableStaticMeshComponent> LeftRoller; // 0x02D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> HeartBallProxy; // 0x02E8
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	TObjectPtr<UMaterialInterface> DefaultBallMaterial; // 0x0380
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> head; // 0x0388
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> lHand; // 0x0390
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> rHand; // 0x0398
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<USceneComponent> lowerBody; // 0x03A0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FVector LeftHandVelocity; // 0x03A8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FVector rightHandVelocity; // 0x03C0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FVector LeftHandOnlyVelocity; // 0x03D8
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FVector RightHandOnlyVelocity; // 0x03F0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	FVector LeftHandImpactImpulse; // 0x0408
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	FVector RightHandImpactImpulse; // 0x0420
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="A2")
	float LowerBodyImpactForce = 0.f; // 0x0438
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> SkeletalMeshSimple; // 0x0440
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> FirstPersonSkeletalMeshSimple; // 0x0448
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> SkeletalMeshComplex; // 0x0450
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<USkeletalMesh> FirstPersonSkeletalMeshComplex; // 0x0458
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float handGrabAnimDuration = 0.f; // 0x0460
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UASimpleTimelineComponent> lTrigTimeline; // 0x0468
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UASimpleTimelineComponent> rTrigTimeline; // 0x0470
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDebugAnimData = false; // 0x047A
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2LODComponent> LODComponent; // 0x0480
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UAxTextRenderComponent> NameTagText; // 0x0488
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> hudMeshParent; // 0x0490
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UStaticMesh> hudMesh; // 0x0498
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UWidgetComponent> HUDWidget; // 0x04A0
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UHUDCanvas> HUDCanvas; // 0x04A8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool isLocalPlayer = false; // 0x04B0
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="A2")
	bool isLocalPlayerProxy = false; // 0x04B1
	UPROPERTY(Instanced)
	TObjectPtr<UTeamColors> teamColors; // 0x04B8
	UPROPERTY(EditAnywhere, Category="A2")
	bool BlinkEnable = false; // 0x04C0
	UPROPERTY(EditAnywhere, Category="A2")
	FFloatInterval BlinkDuration; // 0x04C4
	UPROPERTY(EditAnywhere, Category="A2")
	FFloatInterval BlinkDelay; // 0x04CC
	UPROPERTY(EditAnywhere, Category="A2")
	bool CommsVFXEnable = false; // 0x04E0
	UPROPERTY(EditAnywhere, Category="A2")
	FName DefaultCosmeticMeshMetadata; // 0x04E8
	UPROPERTY(EditAnywhere, Category="A2")
	float MaxRenderDistanceInMeters = 0.f; // 0x04F0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 MaxLODForCosmeticUpdate = 0; // 0x04F4
	UPROPERTY(EditAnywhere, Category="A2")
	int32 MaxLODForVFXUpdate = 0; // 0x04F8
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> leftHandSoundComponent; // 0x0500
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> rightHandSoundComponent; // 0x0508
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> headSoundComponent; // 0x0510
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> lowerBodySoundComponent; // 0x0518
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UA2SoundComponent> assignedBodySoundComponent; // 0x0520
	UPROPERTY(BlueprintAssignable)
	FPlayerRendererDelegate OnPoseableMeshSkinnedAssetUpdated; // 0x05A8
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVRControllerState currentControllerState; // 0x05C0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	FReplicatedFrequentData LatestFreqData; // 0x0718
	UPROPERTY()
	FReplicatedClimbingData LatestClimbData; // 0x07B8
	UPROPERTY(Transient)
	FA2PlayerCosmeticsFragment cachedCosmetics; // 0x07E0
	UPROPERTY()
	TObjectPtr<AVRPawn> LinkedPawn; // 0x0950
	UPROPERTY(Transient)
	TObjectPtr<USkinnedAsset> CurrentSkinnedAsset; // 0x0958
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> CurrentSkinnedAssetMaterial; // 0x0960
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> SkinnedAssetPrimaryMaterial; // 0x0968
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> SkinnedAssetFadeMaterial; // 0x0970
	UPROPERTY(Transient)
	TObjectPtr<UA2AnimationSubsystem> AnimationSubsystem; // 0x0978
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	TObjectPtr<UStaticMesh> GhostMesh; // 0x0988
	UPROPERTY(Instanced)
	TObjectPtr<UA2BatchableStaticMeshComponent> GhostMeshComponent; // 0x0990
	UPROPERTY(EditAnywhere, Category="A2")
	float PersonalBubbleAttachmentFadeThreshold = 0.5f; // 0x099C (0.5f from ctor 0x1454a5f30)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	FColor PartyColor; // 0x09A4
	UPROPERTY()
	TObjectPtr<UA2CosmeticLoadout> CosmeticLoadout; // 0x09B8
	UPROPERTY()
	TArray<FName> ItemIdsPerSlot; // 0x09C0
	UPROPERTY()
	TArray<TObjectPtr<UA2BatchableStaticMeshComponent>> WearableComponentsPerSlot; // 0x09D0
	UPROPERTY()
	TArray<FName> SocketsPerSlot; // 0x09E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BallHideTransitionTime = 0.f; // 0x09F4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BallHideDelayAfterCollision = 0.f; // 0x09F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float BallShowDelayAfterGrip = 0.f; // 0x09FC
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerBigBoostAudioEvent; // 0x0A00
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerBigBoostAudioEvent; // 0x0A08
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerBrakingAudioEvent; // 0x0A10
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsSlideBrakeProperties SlideBrakeProperties; // 0x0A18
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerConveyorAudioEvent; // 0x0A68
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerConveyorAudioEvent; // 0x0A70
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerHandSlideRailAudioEvent; // 0x0A78
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerHandSlideRailAudioEvent; // 0x0A80
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DamageVisualEffectDynamicMaterial; // 0x0A88
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UA2AutoAttachStaticMeshComponent> DamageVisualEffectMeshComponent; // 0x0A90
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabEnemyAudioEvent; // 0x0A98
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabGeoAudioEvent; // 0x0AA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerGrabTeammateAudioEvent; // 0x0AA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> LowerBodyImpact; // 0x0AB0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerBodyCollideAudioEvent; // 0x0AC0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerHeadImpactAudioEvent; // 0x0AC8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> PlayerHeadImpactSpeed; // 0x0AD0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerBodySlideAudioEvent; // 0x0AD8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerBodySlideAudioEvent; // 0x0AE0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsMeshProperties HandSlapMeshEffectProperties; // 0x0AF0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float HandSlapImpactMinimumImpulse = 0.f; // 0x0B80
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerPaddleAttackAudioEvent; // 0x0B88
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PlayerPaddleReleaseAudioEvent; // 0x0B90
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> HandImpactImpulse; // 0x0BA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> HandSpeedRelativeToPlayer; // 0x0BA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> HandSpeedRelativeToWorld; // 0x0BB0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> PlayerSpeed; // 0x0BB8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsTrailProperties SlidingTrailProperties; // 0x0BC0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartHandSlideAudioEvent; // 0x0C48
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopHandSlideAudioEvent; // 0x0C50
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerSlideBrakeAudioEvent; // 0x0C58
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopPlayerSlideBrakeAudioEvent; // 0x0C60
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartPlayerSlidePaddleAudioEvent; // 0x0C68
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> HandballOnAudioEvent; // 0x0C70
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> HandballOffAudioEvent; // 0x0C78
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bBatchThrusterEffects = false; // 0x0C80
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LeftLocalThrusterMeshComponent; // 0x0C88
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> LeftRemoteThrusterMeshComponent; // 0x0C90
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RightLocalThrusterMeshComponent; // 0x0C98
	UPROPERTY(VisibleAnywhere, Instanced, Category="A2")
	TObjectPtr<UStaticMeshComponent> RightRemoteThrusterMeshComponent; // 0x0CA0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StartThrustLoopAudioEvent; // 0x0CA8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopThrustLoopAudioEvent; // 0x0CB0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkRtpc> ThrustersEmptyRTPC; // 0x0CB8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FA2VisualEffectsTrailProperties ThrusterTrailProperties; // 0x0CC0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ThrustReleaseAudioEvent; // 0x0D48
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> HighSpeedWindAudioEvent; // 0x0D50
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 LODAtWhichSFXAreDisabled = 0; // 0x0D5C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	int32 LODAtWhichVFXAreDisabled = 0; // 0x0D60
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bShowLODDebug = false; // 0x0D7A

	UFUNCTION(BlueprintCallable, Category="A2")
	void ApplyCosmeticMeshMetadata(FName NewCosmeticMeshMetadataName, bool ForceDirty, bool ForceFirstPerson); // thunk 0x145387f80
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void BigBoostChanged(const bool bIsActive); // thunk 0x145388090
	UFUNCTION()
	static void BindLuauClasses(ULuauVM* luauVM, UWorld* world); // thunk 0x145388120
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void BrakingChanged(const bool bIsActive); // thunk 0x145388260
	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableAllSoundComponents(); // thunk 0x1453882f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void EnableAllSoundComponents(); // thunk 0x145388330
	UFUNCTION(BlueprintPure, Category="A2")
	bool IsRenderingEnabled() const; // thunk 0x1453884d0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftClimbingChanged(const bool bIsActive, const bool bGrabbingPlayer, const bool bTeammate); // thunk 0x145388500
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftGrabConveyorChanged(const bool bIsOnConveyor, const bool bIsGrindRail); // thunk 0x145388620
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftSlidePaddlingChanged(const bool bIsActive, const FVector& LeftHandSpeed, const FVector& LeftHandImpulse, const FVector& LeftHandOnlySpeed); // thunk 0x1453886f0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftSlidingChangedSFX(const bool bIsActive); // thunk 0x1453888a0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LeftSlidingChangedVFX(const bool bIsActive); // thunk 0x145388930
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void LowerBodyCollisionChanged(const bool bIsActive, const float ImpactForce); // thunk 0x1453889c0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void OnHeadImpact(const FVector& ImpactVelocity); // thunk 0x145388bb0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightClimbingChanged(const bool bIsActive, const bool bGrabbingPlayer, const bool bTeammate); // thunk 0x145389f30
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightGrabConveyorChanged(const bool bIsOnConveyor, const bool bIsGrindRail); // thunk 0x14538a050
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightSlidePaddlingChanged(const bool bIsActive, const FVector& RightHandSpeed, const FVector& RightHandImpulse, const FVector& RightHandOnlySpeed); // thunk 0x14538a120
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightSlidingChangedSFX(const bool bIsActive); // thunk 0x14538a2d0
	UFUNCTION(BlueprintNativeEvent, Category="A2")
	void RightSlidingChangedVFX(const bool bIsActive); // thunk 0x14538a360
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHeartBallProxyVisibility(const bool bNewVisibility) const; // thunk 0x14538a410
	UFUNCTION()
	void SetPlayerMaterial(const FColor& RoleColor, const FTeamColor& CurrentTeamColor, const int8 TeamIndex, const bool bIsInMyParty); // thunk 0x14538a4a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRendererVisibility(bool bNewVisibility, int32 NewVisibilityFlags); // thunk 0x14538a670
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetRenderingEnabled(bool bEnable); // thunk 0x14538a740
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void ShieldingChanged(bool isActive);
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHandRollers(const bool& bUseComplexMesh); // thunk 0x14538a9a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHUD(bool bShow); // thunk 0x14538a7f0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHUDMesh(bool bShow); // thunk 0x14538a880
	UFUNCTION(BlueprintCallable, Category="A2")
	void ShowHUDWidget(bool bShow); // thunk 0x14538a910
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void StunnedChanged(bool isStunned);
	UFUNCTION(BlueprintCallable, Category="A2")
	void UpdateLocalHUD(); // thunk 0x14538aa80
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void UpdateMaxDrawDistanceOfHandComponents(float MaxDrawDistance);
	UFUNCTION(BlueprintPure, Category="A2")
	UA2CosmeticLoadout* GetCosmeticLoadout() const; // thunk 0x144bfed90

	APlayerRenderer();

	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	/** IA2LODChild slot 2 override, shipping 0x1454c91d0 (mc helper #42). */
	virtual void OnLODUpdated(float Distance, bool bInView) override;
	/** shipping 0x1454aedd0 (mc helper #46; name INFERRED; callers OnLODUpdated, ApplyChassisMetadata): attaches HeartBallProxy / RightRoller /
	 *  LeftRoller to the animation instance's ball sockets once (bNonReflected_941). */
	void AttachBallSockets();
	/** shipping 0x1454142b0[22284] (mc helper #46; name INFERRED; only caller ApplyCosmeticMeshMetadata 0x1454ad630): applies a chassis item. */
	void ApplyChassisMetadata(const FA2ItemChassisMetadata* Chassis, bool ForceDirty, bool ForceFirstPerson);

	// Non-reflected members. Offsets are LABELS (Theo's ruling): APlayerRenderer is not laid out to shipping (reflected members
	// unpadded, editor AActor differs); layoutfix #1's generator will pad it later. Notes on a member go on the line above it.
	float RollerSphereRadius = 0.1f; // shipping +0x2D8 (label; class not laid out to shipping)
	bool bSoundComponentsDisabled = false; // shipping +0x548 (label; class not laid out to shipping)
	// meaning unknown
	float NonReflected_5D8 = 1500.f; // shipping +0x5D8 (label; class not laid out to shipping)
	// checked before starting slide VFX trails; toggled by OnLODUpdated 0x1454c91d0 (1 = hidden by LOD, despite the name)
	bool bHeartBallVisible = false; // shipping +0x5DC (label; class not laid out to shipping)
	float BlinkDurationCurrent = 0.f; // shipping +0x4F8 (label; class not laid out to shipping)
	float BlinkDelayCurrent = 0.f; // shipping +0x4FC (label; class not laid out to shipping)
	float CommsVFXTimer = 0.f; // shipping +0x504 (label; class not laid out to shipping)
	float HUDSpeedUpdateTimer = 0.f; // shipping +0x8D8 (CL 31419; label; class not laid out to shipping)
	float HUDPacketLossUpdateTimer = 0.f; // shipping +0x8DC (CL 31419; label)
	bool bShowNetDebugText = false; // shipping +0x8E0 (CL 31419; label)
	int32 MissedInputCount = -1; // shipping +0x930 (CL 31419; label)
	int32 MissedInputBufferCount = -1; // shipping +0x934 (CL 31419; label)
	// CL 31419: the round-trip time and boost percentage are no longer in FReplicatedFrequentData; the renderer keeps its own copies.
	float LatestRoundTripTime = 0.f; // shipping +0x938 (seconds; UpdateLocalHUD shows it as "RTT: %dms")
	float LatestBoostPercentage = 0.f; // shipping +0x93C (UpdateLocalHUD -> UHUDCanvas::UpdateBoostMeter)
	// Character scene (bin1 #6, Theo-approved additive): written by UA2CharacterSceneManagerComponent::TickComponent.
	// ctor 0x8-byte -1 store with +0x948; -1 = no animation manager slot
	int32 AnimationInstanceId = -1; // shipping +0x944 (label; class not laid out to shipping)
	int32 CharacterSceneNumLODs = -1; // shipping +0x9A8 (ctor 0x1454a74ae: -1; label; class not laid out to shipping)
	int32 CharacterSceneDesiredLOD = -1; // shipping +0x9AC (ctor: -1)
	int32 CharacterSceneVisibleLOD = -1; // shipping +0x9B0 (ctor 0x1454a74b9: -1)

	float CharacterSceneDistance = 0.f; // shipping +0x9B4 (CL 31419; label)

	// 0x1454d5ce0 (only caller: UA2CharacterSceneManagerComponent::TickComponent; name inferred).
	void SetCharacterSceneLODs(int32 InNumLODs, int32 InDesiredLOD, int32 InVisibleLOD);
	// 0x1454d4fc0 (CL 31419; only caller: UA2CharacterSceneManagerComponent::TickComponent; name inferred): stores the view distance.
	void SetCharacterSceneDistance(float InDistance);
	// 0x1454bcf90 (name inferred; caller AVRPawn::UpdatePersonalBubbleFade): the character-scene distance once the scene manager has
	// ticked this renderer, else the distance from the game instance's view origin to the root component.
	float GetCharacterSceneDistance() const;
	bool bBodySlideAudioActive = false; // shipping +0xA98 (label; class not laid out to shipping)
	float LeftHandSlideStartTime = 0.f; // shipping +0xB78 (label; class not laid out to shipping)
	float RightHandSlideStartTime = 0.f; // shipping +0xB7C (label; class not laid out to shipping)
	bool bAudioDisabledByLOD = false; // shipping +0xD38 (label; class not laid out to shipping)
	bool bLeftHandSlidingSFX = false; // shipping +0xD4C (label; class not laid out to shipping)
	bool bRightHandSlidingSFX = false; // shipping +0xD4D (label; class not laid out to shipping)
	// both Left/Right VFX handlers write this same byte
	bool bLeftHandSlidingVFX = false; // shipping +0xD4E (label; class not laid out to shipping)
	// read by OnLODUpdated 0x1454c91d0 for RightRoller's trail (+0xD4E is LeftRoller's there); no writer identified (mc helper #46)
	bool bRightHandSlidingVFX = false; // shipping +0xD4F (label; class not laid out to shipping)
	bool bLowerBodyColliding = false; // shipping +0xD54 (label; class not laid out to shipping)
	bool bLeftOnConveyor = false; // shipping +0xD55 (label; class not laid out to shipping)
	bool bLeftOnGrindRail = false; // shipping +0xD56 (label; class not laid out to shipping)
	bool bRightOnConveyor = false; // shipping +0xD57 (label; class not laid out to shipping)
	bool bRightOnGrindRail = false; // shipping +0xD58 (label; class not laid out to shipping)
	bool bBigBoostActive = false; // shipping +0xD59 (label; class not laid out to shipping)
	// meaning unknown
	bool bNonReflected_9C8 = true; // shipping +0x9F0 (CL 31419; label; class not laid out to shipping): chassis dirty, read/cleared by ApplyChassisMetadata 0x1454ad230

	// ctor 0x14540d17f[22284]..0x14540d1a0[22284] (mc helper #42): -1/-1/1/1, read by the remote hand-roller update 0x14544b3e0[22284]; meaning unknown
	float NonReflected_360 = -1.f; // shipping +0x360 (label; class not laid out to shipping)
	float NonReflected_364 = -1.f; // shipping +0x364 (label; class not laid out to shipping)
	float NonReflected_370 = 1.f; // shipping +0x370 (label; class not laid out to shipping)
	float NonReflected_374 = 1.f; // shipping +0x374 (label; class not laid out to shipping)
	// ctor 0x14540c0ec[22284] (mc helper #42): -1; meaning unknown
	int32 NonReflected_D44 = -1; // shipping +0xD44 (label; class not laid out to shipping)
	bool bGhostActive = false;            // shipping +0x998 (CL 31419 ctor; SetGhostMode 0x1454bacd0; label)
	float CurrentFadeValue = -1.f;        // shipping +0x9A0 (CL 31419 ctor; UpdatePersonalBubbleFade 0x1454de5e0; label)
	int32 RendererVisibilityFlags = 62;   // shipping +0xD7C (CL 31419 ctor; SetRendererVisibility 0x1454d5d40; label)

	// Local hand state pushed by the AVRPawn every tick (setters below); read by the local hand-roller update 0x14544a560[22284]. Names inferred.
	FQuat RollerRotation[2] = { FQuat::Identity, FQuat::Identity }; // shipping +0x2F0 / +0x310 (label) roller rotation relative to the hand (0x14544a560[22284])
	FVector RollerAngularVelocity[2] = { FVector::ZeroVector, FVector::ZeroVector }; // shipping +0x330 / +0x348 (label) spin kept for coasting
	float TimeSinceRollerContact[2] = { 0.f, 0.f }; // shipping +0x368 / +0x36C (label)
	/** 0x14543b920[22284]: snaps the rollers and the heart ball proxy onto their socket attachments. */
	void SnapRollersToSockets();
	/** 0x14544a560[22284]: local-player hand rollers (spin + ball visibility). */
	void UpdateLocalRollers(float DeltaTime);
	/** 0x14544b3e0[22284]: other players' hand rollers. */
	void UpdateRemoteRollers(float DeltaTime);
	FVector LeftHandContactDelta = FVector::ZeroVector;   // shipping +0x550 (label) hand start location - hand collision location
	FVector RightHandContactDelta = FVector::ZeroVector;  // shipping +0x568 (label)
	FVector LeftHandContactNormal = FVector::ZeroVector;  // shipping +0x580 (label)
	FVector RightHandContactNormal = FVector::ZeroVector; // shipping +0x598 (label)
	bool bRightHandHolding = false;                       // shipping +0x5B0 (label)
	bool bLeftHandHolding = false;                        // shipping +0x5B1 (label)
	float RightGripValue = 0.f;                           // shipping +0x5B4 (label)
	float LeftGripValue = 0.f;                            // shipping +0x5B8 (label)
	bool bRightHandCarving = false;                       // shipping +0x5BC (label)
	bool bLeftHandCarving = false;                        // shipping +0x5BD (label)
	float RightCarvingTurnForce = 0.f;                    // shipping +0x5C0 (label)
	float LeftCarvingTurnForce = 0.f;                     // shipping +0x5C4 (label)

	/** 0x1454bd470 (name inferred): LatestFreqData.baseVelocity (+0x788). */
	FVector GetReplicatedBaseVelocity() const { return LatestFreqData.baseVelocity; }
	/** 0x1454bd360 (name inferred): a local renderer's hand contact normal, otherwise the root component's up vector. */
	FVector GetHandContactNormal(bool bLeftHand) const;
	/** shipping 0x145440b80[22284] (name inferred): stores one hand's contact delta and normal. */
	void SetHandContact(bool bLeftHand, const FVector& Delta, const FVector& Normal);
	/** shipping 0x1454d5a40 (name inferred): first-person hand pose inputs to the animation manager, plus the grip values. */
	void SetHandPoseInputs(float InLeftGrip, float InLeftTrigger, float InRightGrip, float InRightTrigger);
	/** shipping 0x145440d00[22284] (name inferred) */
	void SetHandsHolding(bool bLeftHolding, bool bRightHolding);
	/** shipping 0x1454d5890 (name inferred): carving flags / turn forces, and the hand sound RTPCs unless the sound components are disabled. */
	void SetHandsCarving(bool bLeftCarving, bool bRightCarving, float InLeftTurnForce, float InRightTurnForce);

	// Lua-exposed cvar caches written in BeginPlay (+0x378..+0x37B)
	uint8 CachedSettingBytes[4] = {}; // shipping +0x378 (label; class not laid out to shipping)

	// Push path (bin1 #10). Shared by replay playback (UA2ReplaySystem::ApplyFrame, UInstantReplaySubsystem::Tick) and
	// AA2PlayerProxy::Tick's visible path (0x14537a848[22284]). Names inferred.
	// UpdateFromFragments: last Data.baseVelocity
	FVector PrevBaseVelocity = FVector::ZeroVector; // shipping +0x900 (label; class not laid out to shipping)
	// UpdateFromFragments: last CurrentPawnTrans translation
	FVector PrevRootLocation = FVector::ZeroVector; // shipping +0x918 (label; class not laid out to shipping)
	// UpdateFloorPlane; not written by the ctor
	FPlane4f FloorPlane; // shipping +0x950 (label; class not laid out to shipping)

	/** 0x1454ae320 (CL 31419; 0x1454152f0[22284]): builds an FA2PlayerTransformsFragment from Data and forwards everything to UpdateFromFragments.
	 *  CL 31419 adds the climbing data (split out of FReplicatedFrequentData). */
	void PushReplicatedState(const FReplicatedFrequentData& Data, const FReplicatedClimbingData& ClimbData, const FA2PlayerCosmeticsFragment& Cosmetics);
	/** 0x1454b9b00 (CL 31419; name inferred, only caller AA2PlayerProxy::Tick): DestroyComponent(false) on HUDWidget, then hudMeshParent. */
	void DestroyHUDComponents();
	/** 0x1454b9b70 (CL 31419; name inferred, only caller AA2PlayerProxy::Tick): DestroyComponent(false) on the components a proxy renderer
	 *  does not use (ghost mesh, name tag, trigger timelines, HUD, sounds, thruster meshes, damage effect mesh). */
	void DestroyProxyComponents();
	/** 0x1454146b0[22284] (callers 0x1454152f0[22284] and 0x145416000[22284]): applies transforms, velocities, cosmetics and animation for one frame. */
	void UpdateFromFragments(const FA2PlayerTransformsFragment& Transforms, const FReplicatedFrequentData& Data,
		const FReplicatedClimbingData& ClimbData, const FA2PlayerCosmeticsFragment& Cosmetics, const FVRControllerState* ControllerState);
	/** 0x1454364e0[22284]: FloorPlane = plane through the root lowered by headToFloorDistance along the actor up vector. */
	void UpdateFloorPlane();
	/** 0x145440d50[22284]: NameTagText text (skipped for the local player / local proxy or when unchanged). Name taken by value. */
	void SetNameTag(FString Name);
	/** 0x145448dc0[22284] (called by UpdateFromFragments): blink/comms scalars, name-tag colour, loadout colours, wearables, cachedCosmetics. */
	void ApplyCosmeticsFragment(const FA2PlayerCosmeticsFragment& Cosmetics);
	/** 0x145448930[22284] (called by UpdateFromFragments when AnimationInstanceId != -1 && AnimationSubsystem): animation inputs. */
	void UpdateAnimationInputs(const FA2PlayerTransformsFragment& Transforms);
	/** 0x145447760[22284] (tail of UpdateFromFragments, DeltaTime = World->GetDeltaSeconds()): replicated-flag change events, RTPCs, HUD, blink. */
	void TickStateEffects(float DeltaTime);

	// State-effect helpers called by TickStateEffects (bin1 #11). Unnamed non-UFUNCTION members in shipping; names inferred.
	/** 0x145430d90[22284] / 0x14543ca50[22284]: slide-brake sound on the hand sound component (PlayerSpeed RTPC + start/stop event). */
	void UpdateLeftSlideBrakeSFX(bool bActive);
	void UpdateRightSlideBrakeSFX(bool bActive);
	/** 0x145430e80[22284] / 0x14543cb40[22284]: slide-brake sparks (activate + orient along the hand impact impulse, or deactivate). */
	void UpdateLeftSlideBrakeVFX(bool bActive);
	void UpdateRightSlideBrakeVFX(bool bActive);
	/** 0x145441ce0[22284]: hand-slap mesh effect at the hand, oriented along Impulse (UA2VisualEffectsSubsystem::AddMeshEffect). */
	void SpawnHandSlapEffect(bool bRightHand, const FVector& Impulse);
	/** 0x145444f30[22284]: thrust loop start / stop + release sound. */
	void UpdateThrusterSFX(bool bActive, bool& bStateFlag, UA2SoundComponent* SoundComponent);
	/** 0x145444fe0[22284]: thruster mesh show/hide (batched or SetHiddenInGame) and trail (remote players only). bRightHand is unused in shipping. */
	void UpdateThrusterVFX(bool bRightHand, bool bActive, bool& bStateFlag, UStaticMeshComponent* LocalMesh, UStaticMeshComponent* RemoteMesh);
	/** 0x145446d30[22284] (tail of TickStateEffects): turns the SFX / VFX off when CharacterSceneVisibleLOD reaches LODAtWhichSFX/VFXAreDisabled and
	 *  replays the active effects when it drops below again. */
	void UpdateLODEffects();

	/** 0x145413b90[22284] (bin1 #13; only caller ApplyCosmeticsFragment; name inferred): per slot, applies the equipped item's catalog
	 *  metadata (colour preset, chassis, pattern, eyes, badge) and creates/attaches the wearable mesh components. */
	void ApplyEquippedItems(const TArray<FName>& EquippedItems);
	/** 0x1454ac7f0 (CL 31419; name INFERRED): Vec4 params Color1..Emissive onto the chassis, rollers, heart / personal ball and inheriting wearables. */
	void SetChassisColors(const FVector4f& Color1, const FVector4f& Color2, const FVector4f& Color3, const FVector4f& Emissive);
	/** 0x1454ac730 (CL 31419; name INFERRED): PatternTextureIndex onto the chassis and colour-inheriting wearables. */
	void SetPatternTextureIndex(float TextureIndex);
	/** 0x1454d63f0 (CL 31419; name INFERRED): roller sliding trail on / off. */
	void SetRollerTrailVFX(USceneComponent* Roller, bool bEnable);
	/** 0x1454d6340 (CL 31419; name INFERRED): one hand's slide-brake sparks on / off (not for the local player proxy). */
	void SetSlideBrakeHandVFX(bool bRightHand, bool bEnable);
	/** 0x1454bacd0 (CL 31419; name INFERRED): ghost mesh on / off. */
	void SetGhostMode(bool bGhost);
	/** 0x1454de5e0 (CL 31419; name INFERRED): personal-bubble fade (material swap, visibility threshold, FadeValue params). */
	void UpdatePersonalBubbleFade(float InFadeValue);

	// Non-reflected state for the per-update visuals (bin1 #11). Labels as above. Ctor 0x1454a5f30 zeroes
	// +0x930..+0x941, +0x978, +0xD38/+0xD39, +0xD48..+0xD57; +0x4F4 = 0 through the qword store of BlinkDelay.Max (+0x4F0).
	// EA2CosmeticMaterialScalarParam::BlinkValue, 0..1; TickStateEffects
	float BlinkValue = 0.f; // shipping +0x4F4 (label; class not laid out to shipping)
	// ApplyCosmeticsFragment: party state last applied
	bool bCachedCosmeticsInParty = false; // shipping +0x978 (label; class not laid out to shipping)
	// previous LatestFreqData flags, TickStateEffects change detection (+0x930..+0x940)
	bool bPrevLeftThrusterActive = false; // shipping +0x930 (label; class not laid out to shipping)
	bool bPrevRightThrusterActive = false; // shipping +0x931 (label; class not laid out to shipping)
	bool bPrevLeftClimbing = false; // shipping +0x932 (label; class not laid out to shipping)
	bool bPrevRightClimbing = false; // shipping +0x933 (label; class not laid out to shipping)
	bool bPrevLeftSliding = false; // shipping +0x934 (label; class not laid out to shipping)
	bool bPrevRightSliding = false; // shipping +0x935 (label; class not laid out to shipping)
	bool bPrevLeftSlideBrake = false; // shipping +0x936 (label; class not laid out to shipping)
	bool bPrevRightSlideBrake = false; // shipping +0x937 (label; class not laid out to shipping)
	bool bPrevLeftColliding = false; // shipping +0x938 (label; class not laid out to shipping)
	bool bPrevRightColliding = false; // shipping +0x939 (label; class not laid out to shipping)
	bool bPrevLowerBodyColliding = false; // shipping +0x93A (label; class not laid out to shipping)
	bool bPrevLeftSlidePaddling = false; // shipping +0x93B (label; class not laid out to shipping)
	bool bPrevRightSlidePaddling = false; // shipping +0x93C (label; class not laid out to shipping)
	bool bPrevStunned = false; // shipping +0x93D (label; class not laid out to shipping)
	bool bPrevShielding = false; // shipping +0x93E (label; class not laid out to shipping)
	bool bPrevBigBoosting = false; // shipping +0x93F (label; class not laid out to shipping)
	bool bPrevBraking = false; // shipping +0x940 (label; class not laid out to shipping)
	// gates the hand-roller update 0x14544b3e0[22284]; writer not identified
	bool bNonReflected_941 = false; // shipping +0x941 (label; class not laid out to shipping)
	// name inferred from +0xD38 bAudioDisabledByLOD; gates the slide-brake VFX
	bool bVFXDisabledByLOD = false; // shipping +0xD39 (label; class not laid out to shipping)
	bool bLeftSlideBrakeSFX = false; // shipping +0xD48 (label; class not laid out to shipping)
	bool bLeftSlideBrakeVFX = false; // shipping +0xD49 (label; class not laid out to shipping)
	bool bRightSlideBrakeSFX = false; // shipping +0xD4A (label; class not laid out to shipping)
	bool bRightSlideBrakeVFX = false; // shipping +0xD4B (label; class not laid out to shipping)
	bool bLeftThrusterSFX = false; // shipping +0xD50 (label; class not laid out to shipping)
	bool bRightThrusterSFX = false; // shipping +0xD51 (label; class not laid out to shipping)
	bool bLeftThrusterVFX = false; // shipping +0xD52 (label; class not laid out to shipping)
	bool bRightThrusterVFX = false; // shipping +0xD53 (label; class not laid out to shipping)

	/** shipping 0x1454dc490 (name INFERRED; AVRPawn::OnRep_Health): DamageVisualEffectMeshComponent (+0xA90) hidden at 100 health;
	 *  otherwise shown and its dynamic material (+0xA88, created on first use) gets scalar "Health". */
	void UpdateHealthVisualEffect(float Health);
	/** shipping 0x1454c5cd0 (name INFERRED; AVRPawn::OnRep_PersonalBall): cachedCosmetics.timestamp (+0x7E0) = {-1, 0} and every
	 *  ItemIdsPerSlot entry (+0x9C0) = None, so the next fragment update re-applies all cosmetics. */
	void InvalidateCachedCosmetics();
};
