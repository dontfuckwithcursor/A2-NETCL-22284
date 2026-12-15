// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2PreventQuestCheatingComponent.generated.h"

class AVRPawn;
class USceneComponent;

// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2PreventQuestCheatingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FA2OnCheated);
	UPROPERTY(BlueprintAssignable)
	FA2OnCheated OnCheated; // 0x00A8
	UPROPERTY(Transient, Instanced)
	TObjectPtr<USceneComponent> ActiveComponent; // 0x00B8

	UFUNCTION()
	void OnThrustersStateChanged(const AVRPawn* Pawn, const bool bOn); // thunk 0x14532f390
	UFUNCTION(BlueprintCallable, Category="A2")
	void StartPreventCheating(USceneComponent* StartingComponent, const FA2PreventQuestCheatingParams& Parameters); // thunk 0x145330140
	UFUNCTION(BlueprintCallable, Category="A2")
	void StopPreventCheating(const USceneComponent* StoppingComponent); // thunk 0x145330220

	FA2PreventQuestCheatingParams Params; // shipping +0xC0 (non-reflected; name INFERRED): the active parameters
	FTimerHandle FailTimer;               // shipping +0xC8 (non-reflected; name INFERRED): runs while thrusters are held during a quest

private:
	/** 0x1455785c0 (name INFERRED; FailTimer callback): clears every thruster lock, tops energy up to 0.15, hides the warning and fails the quest. */
	void HandleThrusterFailure();
};
