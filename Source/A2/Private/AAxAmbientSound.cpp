#include "AAxAmbientSound.h"
#include "UAxSoundComponent.h"
#include "Wwise/Stats/AkAudio.h"

// native thunk 0x145358a90
// CL 31419 BeginPlay override (bp1.c)
void AAxAmbientSound::BeginPlay()
{
	Super::BeginPlay();
	SetHidden(true); // 0x14350fb40: bHidden (bit 7 of the +0x64 replication bitfield) with push-model dirty
	if (AutoPost) // +0x2A9
	{
		StartAmbientSound(); // StartPlaying 0x14541b090
	}
}

void AAxAmbientSound::StartAmbientSound()
{

	// impl 0x14541ae60 -> 0x14541b090 (StartPlaying). As in shipping, a null SoundComponent falls through to the dereference.
	if (SoundComponent == nullptr || !SoundComponent->HasActiveEvents()) // +0x2A0, 0x1452a3630
	{
		if (SoundComponent->AkAudioEvent != nullptr) // +0x248
		{
			SoundComponent->PostAssociatedAkEvent(0, FOnAkPostEventCallback()); // vtable +0x5F0
		}
		else
		{
			UE_LOG(LogAkAudio, Warning, TEXT("AAxAmbientSound::StartPlaying: Failed to post invalid AkAudioEvent on actor '%s'."), *GetName()); // record 0x148655d18 (:81)
		}
	}
}

// native thunk 0x145358ad0
void AAxAmbientSound::StopAmbientSound()
{

	// impl 0x14541b610
	if (SoundComponent != nullptr && SoundComponent->HasActiveEvents()) // 0x1452a3630
	{
		SoundComponent->Stop(); // vtable +0x618
	}
}

