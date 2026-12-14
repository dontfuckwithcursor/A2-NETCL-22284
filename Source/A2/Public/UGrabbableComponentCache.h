// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/WorldSubsystem.h"
#include "UGrabbableComponentCache.generated.h"

class AGrabbableActor;
class UGrabbableComponent;


// shipping size 0x40
UCLASS(Blueprintable, BlueprintType)
class A2_API UGrabbableComponentCache : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;

	// Non-reflected members (shipping offsets)
	TArray<AGrabbableActor*> GrabPool; // shipping +0x30

	/** 0x14557dda0 (name INFERRED): detaches Grabbable's AGrabbableActor and puts it back in GrabPool. */
	void ReturnToPool(UGrabbableComponent* Grabbable);
	/** 0x14557cee0 (name INFERRED): last pooled actor's grabbable (bIsClimbable cleared), or null when the pool is empty. */
	UGrabbableComponent* PopFromPool();
};
