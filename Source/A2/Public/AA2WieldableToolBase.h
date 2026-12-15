// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AA2ToolBase.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "UObject/NoExportTypes.h"
#include "AA2WieldableToolBase.generated.h"

class AVRPawn;
class UGrabComponent;

// shipping size 0x2C8
UCLASS(Blueprintable, BlueprintType, Abstract, Config=Engine)
class A2_API AA2WieldableToolBase : public AActor
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(FDelegateTriggerAction, AVRPawn*, OwnerPawn, UGrabComponent*, InGrabber, bool, ActionState, EControllerHand, Hand);
	UPROPERTY(VisibleAnywhere, BlueprintAssignable, BlueprintCallable, Category="A2")
	FDelegateTriggerAction OnTriggerAction; // 0x02A0
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TObjectPtr<AVRPawn> HoldingPawn; // 0x02B0
	UPROPERTY(BlueprintReadOnly, Instanced, Category="A2")
	TObjectPtr<UGrabComponent> Grabber; // 0x02B8
	UPROPERTY(BlueprintReadOnly, Category="A2")
	bool bIsGrabbed = false; // 0x02C0

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // slot 115, 0x14556aa00

	UFUNCTION(BlueprintPure, Category="A2")
	AVRPawn* GetVRPawn() const; // thunk 0x143313f30
	UFUNCTION(NetMulticast, Reliable, BlueprintCallable, Category="A2")
	void Multicast_TriggerAction(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand); // thunk 0x14534d290
	UFUNCTION()
	virtual void OnGrabbed(UGrabComponent* GrabComponent); // thunk 0x145353390 -> vtable slot 228 (0x145573d20)
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnGrabbed_BP(UGrabComponent* GrabComponent);
	UFUNCTION()
	virtual void OnReleased(UGrabComponent* GrabComponent); // thunk 0x143bc8380 -> vtable slot 229 (0x145577b90)
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void OnReleased_BP(UGrabComponent* GrabComponent);
	UFUNCTION()
	virtual void OnThrown(UGrabComponent* GrabComponent, const FVector& ThrowVelocity, const FVector& ThrowAngularVelocity); // thunk 0x145353d60 -> vtable slot 230 (0x1455785b0)
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetHoldingPawn(AVRPawn* NewPawn); // thunk 0x145353f50
	UFUNCTION(BlueprintCallable, Category="A2")
	void TriggerAction(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand); // thunk 0x145353fe0
	UFUNCTION(BlueprintImplementableEvent, Category="A2")
	void TriggerAction_BP(AVRPawn* OwnerPawn, UGrabComponent* InGrabber, bool ActionState, EControllerHand Hand);
};
