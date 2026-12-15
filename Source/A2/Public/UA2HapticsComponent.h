// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UA2HapticsComponent.generated.h"

class UMetaXRHapticClip;
class UMetaXRHapticsPlayerComponent;

// shipping size 0xB8
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2HapticsComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UMetaXRHapticsPlayerComponent> LeftHaptics; // 0x00A8
	UPROPERTY(Instanced)
	TObjectPtr<UMetaXRHapticsPlayerComponent> RightHaptics; // 0x00B0

	UA2HapticsComponent(); // 0x14555e760

	UFUNCTION(BlueprintCallable, Category="A2")
	void Play(EPlayerHand Hand, UMetaXRHapticClip* HapticClip); // thunk 0x14531e400

	// Non-reflected helpers (hand 0 -> LeftHaptics, otherwise RightHaptics)
	void PlayWithInputs(EPlayerHand Hand, UMetaXRHapticClip* HapticClip, float Amplitude, float FrequencyShift, bool bLooping, int32 Priority); // 0x145579440
	void SetAmplitude(EPlayerHand Hand, float Amplitude);           // 0x14557fa10
	void SetFrequencyShift(EPlayerHand Hand, float FrequencyShift); // 0x1455818e0
	float GetClipDuration(EPlayerHand Hand) const;                  // 0x14556c780
	void Stop(EPlayerHand Hand);                                    // 0x14558f980
};
