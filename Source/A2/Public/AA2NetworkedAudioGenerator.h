// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "GameFramework/Actor.h"
#include "AA2NetworkedAudioGenerator.generated.h"

class UAkAudioEvent;

/** Non-reflected value of AA2NetworkedAudioGenerator::RandomPickHistory: the last two indices handed out for one array (both -1 when new).
 *  Name INFERRED. */
struct FA2RandomPickHistory
{
	int32 Last = -1;       // +0x0
	int32 SecondLast = -1; // +0x4
};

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

	AA2NetworkedAudioGenerator(); // shipping 0x1453dfa60

	virtual void BeginPlay() override; // slot 114, 0x1453ea0e0

	// Non-reflected (shipping offsets, ctor 0x1453dfa60)
	TMap<const void*, FA2RandomPickHistory> RandomPickHistory; // shipping +0x2C0..+0x30F, keyed by &RandomSoundsArray (timer lambda 0x145407d10). Name INFERRED.
	class UA2SoundComponent* NetworkedSound = nullptr; // shipping +0x310 (default subobject "NetworkedSound0", the root component)
	FTimerHandle RandomSoundTimerHandle; // shipping +0x318 (Server_Enable/DisableRandomSoundTimer)

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_PlaySound(UAkAudioEvent* SoundToPlay); // thunk 0x143936e10
	UFUNCTION(Server, Reliable)
	void Server_DisableRandomSoundTimer(); // thunk 0x14349d700
	UFUNCTION(Server, Reliable)
	void Server_EnableRandomSoundTimer(); // thunk 0x14349d720
};
