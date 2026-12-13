// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2NetworkedAudioGenerator.generated.h"

class UAkAudioEvent;

// shipping size 0x320
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API AA2NetworkedAudioGenerator : public AActor
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> RandomSoundsArray; // 0x02A0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 SecondsBetweenRandomSounds = 0; // 0x02B0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 PlusMinusTimerRandomizationPct = 0; // 0x02B4
	UPROPERTY(EditAnywhere, Category="A2")
	bool bStartWithTimerEnabled = false; // 0x02B8

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlaySound(UAkAudioEvent* SoundToPlay); // thunk 0x143936e10
	UFUNCTION(Server, Reliable)
	void Server_DisableRandomSoundTimer(); // thunk 0x14349d700
	UFUNCTION(Server, Reliable)
	void Server_EnableRandomSoundTimer(); // thunk 0x14349d720
};
