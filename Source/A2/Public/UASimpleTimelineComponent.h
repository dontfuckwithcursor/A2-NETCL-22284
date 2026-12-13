// @reconstructed
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "Components/TimelineComponent.h"
#include "UASimpleTimelineComponent.generated.h"


// shipping size 0x148
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UASimpleTimelineComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float duration = 0.f; // 0x00A8
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bManualTick = false; // 0x00AC
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bDebug = false; // 0x00AD

	UFUNCTION(BlueprintPure, Category="A2")
	float GetAlpha() const; // thunk 0x1453575b0
	UFUNCTION(BlueprintPure, Category="A2")
	float GetPlaybackPos() const; // thunk 0x145357600
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayBw(); // thunk 0x145358990
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayFw(); // thunk 0x1453589b0
	UFUNCTION(BlueprintCallable, Category="A2")
	void TickManual(float DeltaTime); // thunk 0x145358af0

	// ctor 0x145466590 (FObjectInitializer::Get() form = default ctor)
	UASimpleTimelineComponent();

	virtual void BeginPlay() override; // slot 118, 0x14546e000
	virtual void TickComponent(float DeltaTime, enum ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override; // slot 121, 0x14548b5a0

	// Non-reflected members (shipping offsets).
	uint8 Pad_00AE[2]; // shipping +0xAE
	FTimeline Timeline; // shipping +0xB0 (0x98 B)
};
