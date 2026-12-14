// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UImGuiDebuggable.h"
#include "UObject/NoExportTypes.h"
#include "UGrabbableComponent.generated.h"

class UGrabComponent;
class URollbackGrabberRef;
class USphereComponent;

// shipping size 0x660
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UGrabbableComponent : public USceneComponent, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDelegateGrabOneParam, UGrabComponent*, GrabComponent);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FDelegateThrown, UGrabComponent*, GrabComponent, const FVector&, ThrowVelocity, const FVector&, ThrowAngularVelocity);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateStolen, UGrabComponent*, GrabbedBy, UGrabComponent*, StolenBy);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FDelegateNewGrabTwoParams, URollbackGrabberRef*, Grabber, UGrabbableComponent*, Grabbable);
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float ClimbableMaxPushOffSpeed = 0.f; // 0x0260
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bRequireTeamToGrab = false; // 0x0264
	UPROPERTY(EditAnywhere, Category="A2")
	bool bAllowOverrideGrab = false; // 0x0265
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool bAllowPaddling = false; // 0x0266
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	bool bAllowStealing = false; // 0x0267
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bFixedGrabPoint = false; // 0x0268
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool bGrabbedByLeftHand = false; // 0x0269
	UPROPERTY(VisibleAnywhere, Category="A2")
	int32 bGrabbedByPlayer = 0; // 0x026C
	UPROPERTY(EditAnywhere, Category="A2")
	bool bIsClimbable = false; // 0x0271
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsGrabbed = false; // 0x0272
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Replicated, Category="A2")
	bool bIsFrozen = false; // 0x0273
	UPROPERTY()
	bool bIsMineLocally = false; // 0x0274
	UPROPERTY(BlueprintReadWrite, Transient, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> Grabber; // 0x0278
	UPROPERTY(Transient)
	TObjectPtr<URollbackGrabberRef> GrabberRef; // 0x0280
	UPROPERTY(EditAnywhere, Category="A2")
	bool bUseGrabBubble = false; // 0x0288
	UPROPERTY(EditAnywhere, Category="A2")
	float GrabBubbleRadius = 0.f; // 0x028C
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InterpSpeed = 0.f; // 0x0290
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MaxOverrideLocalOwnerPingSeconds = 0.f; // 0x0294
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnBeginClimb; // 0x0298
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateNewGrabTwoParams NewOnBeginClimb; // 0x02A8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnEndClimb; // 0x02B8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnGrabbed; // 0x02C8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnReleased; // 0x02D8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnReleasedOnServer; // 0x02E8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnGrabbedOnServer; // 0x02F8
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateStolen OnStolen; // 0x0308
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateThrown OnThrown; // 0x0318
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateGrabOneParam OnProcessHeld; // 0x0328
	UPROPERTY(EditAnywhere, Category="A2")
	EGrabbableConstrainedMovement ConstrainedMovement; // 0x0338
	UPROPERTY(EditAnywhere, Category="A2")
	FTranslateOneAxisParams TranslateOneAxisParams; // 0x0340
	UPROPERTY(EditAnywhere, Category="A2")
	FTranslateTwoAxisParams TranslateTwoAxisParams; // 0x03C0
	UPROPERTY(EditAnywhere, Category="A2")
	FRotateOneAxisParams RotateOneAxisParams; // 0x0440
	UPROPERTY(EditAnywhere, Category="A2")
	FRotateTwoAxisParams RotateTwoAxisParams; // 0x04A8
	UPROPERTY(EditAnywhere, Category="A2")
	FRotateFreeParams RotateFreeParams; // 0x0510
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="A2")
	float DistanceFromGrabberBeforeBreakingGrip = 0.f; // 0x0538
	UPROPERTY(VisibleAnywhere, Transient, Instanced, Category="A2")
	TObjectPtr<USphereComponent> GrabBubble; // 0x0648
	UPROPERTY(EditAnywhere, BlueprintReadOnly, ReplicatedUsing=OnRep_DisableGrabbing, Category="A2")
	bool bDisableGrabbing = false; // 0x0650
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="A2")
	bool bDisableLocalGrabbing = false; // 0x0651
	float LastReleaseTime = -1.f; // shipping +0x640 non-reflected (ctor 0x14555fed0: -1.0; name INFERRED): the ball sim ignores a disc's contacts within 0.1 s after it
	float GrabDisabledUntilTime = 0.f; // shipping +0x654 non-reflected (name INFERRED), compared with the world time by 0x145533490

	/** 0x145533490 (name INFERRED) */
	bool IsGrabDisabled() const;
	/** 0x14556a630 (name INFERRED): OnEndClimb.Broadcast(InGrabber). */
	void BroadcastEndClimb(UGrabComponent* InGrabber);
	/** 0x14557bc10 (name INFERRED): if InGrabber holds this: OnReleased.Broadcast, Grabber = null, bIsGrabbed = false. */
	void ClearGrabber(UGrabComponent* InGrabber);

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	UGrabbableComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// Non-reflected hooks (set by the owning actor, e.g. conveyors / grind rails). Each is a TFunction in shipping.
	TFunction<FVector(const FVector&, const FVector&)> ConveyorVelocityFunc; // shipping +0x2E0
	TFunction<bool()> IsGrabConveyorFunc; // shipping +0x320
	TFunction<bool()> IsConveyorGrindRailFunc; // shipping +0x360
	TFunction<bool(const FVector&)> ShouldEndClimbFunc; // shipping +0x3A0
	float UnknownFloat3E0 = -1.f; // shipping +0x3E0 (usage not identified yet)
	bool bIsPooledGrabbable = false; // shipping +0x260 (between bGrabbedByPlayer +0x25C and bIsClimbable +0x261). Set by the grab-pool
	                                 // cache; UGrabComponent::ReleaseGrabbed returns the owner to GrabPool, GetGrabbableForPrimitive skips it.

	UFUNCTION()
	FVector GetConveyorVelocity(const FVector& Pos, const FVector& PlayerVelocity) const; // thunk 0x14537a360
	UFUNCTION()
	bool GetIsConveyorGrindRail() const; // thunk 0x14537a470
	UFUNCTION()
	bool GetIsGrabConveyor() const; // thunk 0x14537a4a0
	UFUNCTION()
	void OnRep_DisableGrabbing(); // thunk 0x14537af50
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetAllowPaddling(bool bAllow); // thunk 0x14537b680
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetGrabbingDisabled(bool bDisabled); // thunk 0x14537b960
	/** 0x1455830e0 (non-reflected, name INFERRED): when disabling, force-releases the current Grabber and GrabberRef; stores bDisableLocalGrabbing. */
	void SetLocalGrabbingDisabled(bool bDisabled);
	UFUNCTION()
	bool ShouldEndClimb(const FVector& Pos) const; // thunk 0x14537bb70
	/** 0x145586440 (non-reflected, name INFERRED): world transform a held prop takes for HandTransform under ConstrainedMovement. */
	FTransform ComputeHeldTransform(AActor* HeldActor, UPrimitiveComponent* Primitive, const FTransform& HandTransform, const FTransform& GrabToHandTransform) const;
};
