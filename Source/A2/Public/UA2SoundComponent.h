// @reconstructed (CL 31419)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "AkGameObject.h"
#include "UAxSoundComponent.h"
#include "UA2SoundComponent.generated.h"

class AAxAudioZone;
class AVRPawn;

// shipping size 0x2F0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2SoundComponent : public UAxSoundComponent
{
	GENERATED_BODY()
public:
	// CL 31419: no members of its own (0x2F0, same as UAxSoundComponent); the CL 22284 state moved into UAxSoundComponent.

	UFUNCTION()
	void OnLocalPlayerChangedAudioZone(const TArray<AAxAudioZone*>& NewZoneTree); // thunk 0x14533c4c0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SetOcclusionUsingListenerZone(const FString& listenerOcclusionZone); // thunk 0x14533cad0
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeToLocalPlayerChangedAudioZone(); // thunk 0x14533cc70
	UFUNCTION(BlueprintCallable, Category="A2")
	void SubscribeToPlayerEnterExitArena(AVRPawn* Player); // thunk 0x14533cc90

	UA2SoundComponent(const FObjectInitializer& ObjectInitializer); // real Wwise UAkGameObject only has the FObjectInitializer ctor
	virtual void BeginPlay() override; // CL 31419 shipping override
};
