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

	UFUNCTION(BlueprintCallable, Category="A2")
	void Play(EPlayerHand Hand, UMetaXRHapticClip* HapticClip); // thunk 0x14531e400
};
