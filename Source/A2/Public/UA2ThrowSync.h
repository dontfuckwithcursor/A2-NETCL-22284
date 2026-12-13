// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2ThrowSync.generated.h"

class UGrabComponent;
class UGrabbableComponent;

// shipping size 0xB0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2ThrowSync : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UGrabbableComponent> grabbableComponent; // 0x00A8

	UFUNCTION()
	void OnThrown(UGrabComponent* grabComponent, const FVector& throwVelocity, const FVector& throwAngularVelocity); // thunk 0x14534d780

	UA2ThrowSync();
	virtual void BeginPlay() override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
};
