// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "Components/TimelineComponent.h"
#include "AA2TimelineTester.generated.h"

class UCurveFloat;

// shipping size 0x350
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2TimelineTester : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	float duration = 0.f; // 0x02A0
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	bool bUseCurve = false; // 0x02A4
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="A2")
	TObjectPtr<UCurveFloat> curve; // 0x02A8

	UFUNCTION(BlueprintPure, Category="A2")
	float GetAlpha() const; // thunk 0x14534cda0
	UFUNCTION(BlueprintPure, Category="A2")
	float GetPlaybackPos() const; // thunk 0x14534d050
	UFUNCTION()
	void HandleTimelineUpdate(float curVal); // thunk 0x14534d1e0
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayBw(); // thunk 0x14534da10
	UFUNCTION(BlueprintCallable, Category="A2")
	void PlayFw(); // thunk 0x14534da30

	// ctor 0x1453dfb60 (forwards its FObjectInitializer)
	AA2TimelineTester(const FObjectInitializer& ObjectInitializer);

	virtual void BeginPlay() override; // slot 114, 0x1453ea130
	virtual void Tick(float DeltaSeconds) override; // slot 158, 0x14541baa0

	// Non-reflected members (shipping offsets).
	float CurveEventValue = 0.f; // shipping +0x2A8 (written by HandleTimelineUpdate)
	uint8 Pad_02AC[4]; // shipping +0x2AC
	FTimeline Timeline; // shipping +0x2B0 (0x98 B)
};
