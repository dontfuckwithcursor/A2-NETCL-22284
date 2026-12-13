// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2GrabSync.generated.h"

class UGrabComponent;
class UGrabbableComponent;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2GrabSync : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> grabbableComponent; // 0x00A8

	UFUNCTION()
	void OnGrab(UGrabComponent* grabComponent); // thunk 0x14531df10
	UFUNCTION()
	void OnRelease(UGrabComponent* grabComponent); // thunk 0x14531e0c0

	UA2GrabSync();
	virtual void BeginPlay() override;

protected:
	bool bSyncRelease = false; // shipping +0x0B0 (non-reflected; when set, BeginPlay also binds OnRelease)
};
