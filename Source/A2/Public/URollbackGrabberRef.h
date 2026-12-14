// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UObject/NoExportTypes.h"
#include "URollbackGrabberRef.generated.h"

class UA2RollbackPlayer;
class UGrabbableComponent;

// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class A2_API URollbackGrabberRef : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TEnumAsByte<EPlayerHand> Hand; // 0x0028
	UPROPERTY(Transient, Instanced)
	TObjectPtr<UA2RollbackPlayer> Player; // 0x0030

	UFUNCTION(BlueprintPure, Category="A2")
	UGrabbableComponent* GetCurrentGrabbable() const; // thunk 0x14533c170
	UFUNCTION(BlueprintCallable, Category="A2")
	bool IsGrabbing(); // thunk 0x14533c390

	/** shipping +0x38 (non-reflected; name INFERRED): the hand's grabber state inside the owning rollback player's state. */
	FRollbackPlayerGrabberState* GrabberState = nullptr;

	/** 0x14552c920 (non-reflected, name INFERRED): releases this hand's grab inside the rollback player
	 *  (FA2RollbackGrabbingMovement 0x145554e00 on Player->GrabbingMovement, State, Hand, the hand's grabber state, Config, bForced). */
	void ForceRelease(bool bForced);
	/** 0x14552c850 (non-reflected, name INFERRED): makes this hand hold Grabbable. A different held grabbable is force-released first
	 *  (0x145554e00); then FA2RollbackGrabbingMovement::BeginGrab (0x145554510). Holding Grabbable already returns true without a grab. */
	bool ForceGrab(UGrabbableComponent* Grabbable);
	/** 0x14552dfa0 (non-reflected, name INFERRED): this hand's world location from the owning rollback player's state (0x14552e0e0). */
	FVector GetHandLocation() const;
};
