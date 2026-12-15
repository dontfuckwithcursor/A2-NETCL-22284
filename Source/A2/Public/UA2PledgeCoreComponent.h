// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "InputCoreTypes.h"
#include "UObject/NoExportTypes.h"
#include "UA2PledgeCoreComponent.generated.h"

class AVRPawn;
class UA2AnimationSubsystem;
class UA2SoundComponent;
class UAkAudioEvent;
class UGrabComponent;
class UHapticFeedbackEffect_Base;
class URollbackGrabberRef;

// shipping size 0x440
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PledgeCoreComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FA2OnPledgePull, UA2PledgeCoreComponent*, PledgeCore, URollbackGrabberRef*, Grabber);
	UPROPERTY(BlueprintAssignable)
	FA2OnPledgePull OnPledgeCorePull; // 0x00A8
	UPROPERTY(BlueprintAssignable)
	FA2OnPledgePull OnPledgeCoreDisengage; // 0x00B8
	UPROPERTY(Transient)
	TObjectPtr<URollbackGrabberRef> ActiveGrabber; // 0x0130
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float DetectionDelay = 0.2f; // 0x013C (ctor 0x14555ecf0)
	UPROPERTY(Transient)
	TObjectPtr<UA2AnimationSubsystem> AnimSys; // 0x0148
	UPROPERTY(Transient)
	TObjectPtr<AVRPawn> OwningPawn; // 0x0168
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> DisengageAudioEvent; // 0x0178
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ErrorAudioEvent; // 0x0180
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> InitialBuildupAudioEvent; // 0x0188
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> OnGrabAudioEvent; // 0x0190
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PullAudioEvent1; // 0x0198
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> PullAudioEvent2; // 0x01A0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReadyLoopAudioEvent; // 0x01A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ReadyPingAudioEvent; // 0x01B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> ResetAudioEvent; // 0x01B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopAllAudioEvent; // 0x01C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float HandRadius = 5.5f; // 0x01C8 (ctor 0x14555ecf0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FName PledgeSocket; // 0x01CC
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> InInner; // 0x01D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeHeightAngle = 30.f; // 0x0228 (ctor 0x14555ecf0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeLength = 20.f; // 0x022C (ctor 0x14555ecf0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetDefault; // 0x0230
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetLeanForward; // 0x0248
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OriginOffsetLeanSideways; // 0x0260
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LeanForwardAngle = 45.f; // 0x0278 (ctor 0x14555ecf0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float LeanSidewaysAngle = 45.f; // 0x027C (ctor 0x14555ecf0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector OuterSphereOriginOffset; // 0x0280
	UPROPERTY(EditDefaultsOnly, Category="A2")
	FVector InnerConeOriginOffset; // 0x0298
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float InnerConeWidthAngle = 30.f; // 0x02B0 (ctor 0x14555ecf0)
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> InOuter; // 0x02B8
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> OldInInner; // 0x0308
	UPROPERTY(VisibleAnywhere, Category="A2")
	TMap<EControllerHand, bool> OldInOuter; // 0x0358
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> LeftGrabber; // 0x03A8
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool LeftHandAlignedToCore = false; // 0x03B0
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVector LeftHandLocation; // 0x03B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float PalmAlignmentAngle = 60.f; // 0x03D0 (ctor 0x14555ecf0)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float MinTouchDistance = 0.f; // 0x03D4
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float OuterSphereRadius = 9.f; // 0x03D8 (ctor 0x14555ecf0)
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UGrabComponent> RightGrabber; // 0x03E0
	UPROPERTY(VisibleAnywhere, Category="A2")
	bool RightHandAlignedToCore = false; // 0x03E8
	UPROPERTY(VisibleAnywhere, Category="A2")
	FVector RightHandLocation; // 0x03F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	float SpineLength = 35.f; // 0x0408 (ctor 0x14555ecf0)
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2SoundComponent> SoundComponent; // 0x0410
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> CoreOnHaptic; // 0x0420
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> OnHoldHaptic; // 0x0428
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UHapticFeedbackEffect_Base> OnTouchHaptic; // 0x0430
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLogStateChanges = false; // 0x0438
	UPROPERTY(EditAnywhere, Category="A2")
	bool bLogOverlapChanges = false; // 0x0439

	// UActorComponent
	virtual void BeginPlay() override; // slot 118, 0x1455645c0

	UFUNCTION()
	void ReceiveGripAction(AVRPawn* GripOwner, URollbackGrabberRef* Grabber, bool ActionState); // thunk 0x14532f460
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetPledgeEnabled(bool bEnable); // thunk 0x14532ff90
};
