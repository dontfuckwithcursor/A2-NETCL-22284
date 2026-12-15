// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/BoxComponent.h"
#include "Engine/HitResult.h"
#include "UA2TouchInteractableVolumeComponent.generated.h"

class AActor;
class UPrimitiveComponent;

// shipping size 0x590
UCLASS(Blueprintable, BlueprintType, Config=Engine, EditInlineNew)
class A2_API UA2TouchInteractableVolumeComponent : public UBoxComponent
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FDelegateApproachInteractableVolume);
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateApproachInteractableVolume OnEnterVolume; // 0x0568
	UPROPERTY(BlueprintAssignable, BlueprintCallable)
	FDelegateApproachInteractableVolume OnLeaveVolume; // 0x0578

	UFUNCTION()
	void OnPlayerCanInteractBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult); // thunk 0x1453534b0
	UFUNCTION()
	void OnPlayerCanInteractEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex); // thunk 0x145353710

	UA2TouchInteractableVolumeComponent(); // 0x14555f310
	virtual void BeginPlay() override; // slot 118, 0x145564960
};
