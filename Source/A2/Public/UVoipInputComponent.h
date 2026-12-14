// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxSoundComponent.h"
#include "AkAudioInputComponent.h"
#include "UVoipInputComponent.generated.h"

class UAkAudioEvent;

// shipping size 0x360
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UVoipInputComponent : public UAxSoundComponent
{
	GENERATED_BODY()
public:
	UVoipInputComponent(const FObjectInitializer& ObjectInitializer); // ctor 0x1453e47d0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> StopVoipEvent; // 0x02F0

	// UAkComponent / UAkAudioInputComponent overrides (plain virtuals)
	virtual void BeginPlay() override;                                                        // slot 118, 0x1453644d0[22284]
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;                  // slot 119, 0x14536ef50[22284]
	// TODO(ida31419): CL 31419 derives UVoipInputComponent from UAxSoundComponent, not UAkAudioInputComponent, so these
	// UAkAudioInputComponent callbacks have no base slot. Find where 31419 feeds VoIP samples to Wwise and reconstruct that.
#if 0 // CL 22284 reference, not compiled
	virtual bool FillSamplesBuffer(uint32 NumChannels, uint32 NumSamples, float** BufferToFill) override; // slot 200, 0x1453f8f50
	virtual void GetChannelConfig(AkAudioFormat& AudioFormat) override;                       // slot 201, 0x14536ffe0[22284]
#endif // CL 22284 reference

	// Native state (plain members, shipping offsets). The ring buffer has the layout of Audio::TCircularAudioBuffer<float>
	// (InternalBuffer, Capacity, ReadCounter, WriteCounter); its producer (the voice chat capture) is not part of this class.
	// CL 31419 (ctor 0x1453e47d0): the block sits right after StopVoipEvent (22284: +0x478..+0x49C).
	FThreadSafeCounter bVoipActive;      // +0x2F8 (read / cleared with interlocked ops; non-zero = keep the Wwise input alive)
	bool bAudioInputEventPlaying = false; // +0x2FC (cleared by StopAssociatedAudioInputEvent 0x14541b700). Name INFERRED.
	TArray<float> VoipSamples;           // +0x300
	uint32 VoipSamplesCapacity = 0;      // +0x310
	FThreadSafeCounter VoipReadCounter;  // +0x314
	FThreadSafeCounter VoipWriteCounter; // +0x318

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	int32 PostAssociatedAudioInputEvent(); // thunk 0x1453ac4b0
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="A2")
	void StopAssociatedAudioInputEvent(); // thunk 0x1453afb20
};
