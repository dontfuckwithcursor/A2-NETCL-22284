#include "AA2NetworkedAudioGenerator.h"
#include "UA2SoundComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// shipping 0x1453dfa60
AA2NetworkedAudioGenerator::AA2NetworkedAudioGenerator()
{
	PrimaryActorTick.bCanEverTick = false; // byte +0x3A &= ~2
	NetworkedSound = CreateDefaultSubobject<UA2SoundComponent>(TEXT("NetworkedSound0")); // 0x1412e33d0 (transient false, required true)
	SetRootComponent(NetworkedSound); // 0x143510cc0
}

// native thunk 0x143936e10
void AA2NetworkedAudioGenerator::Multicast_PlaySound_Implementation(UAkAudioEvent* SoundToPlay)
{

	// impl 0x145401d60
	NetworkedSound->PostAkEvent(SoundToPlay, 0, nullptr, nullptr); // +0x310, vtable +0x600
}

// native thunk 0x14349d700
void AA2NetworkedAudioGenerator::Server_DisableRandomSoundTimer_Implementation()
{

	// impl 0x1454155b0: clears the random-sound timer unless it is paused
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	FTimerManager& TimerManager = World->GetTimerManager(); // 0x144029540
	if (TimerManager.TimerExists(RandomSoundTimerHandle) && !TimerManager.IsTimerPaused(RandomSoundTimerHandle)) // +0x318, FindTimer 0x143fada60
	{
		World->GetTimerManager().ClearTimer(RandomSoundTimerHandle); // 0x143fb8fa0, then invalidated
	}
}

// native thunk 0x14349d720
// TODO(ida31419 stub): vtable slot 229 0x145415640 (clears the +0x318 timer, then schedules random sounds from the +0x2B0 / +0x2B4
// settings) is not reconstructed.
void AA2NetworkedAudioGenerator::Server_EnableRandomSoundTimer_Implementation()
{
}

void AA2NetworkedAudioGenerator::BeginPlay()
{
	// slot 114, 0x1453ea0e0
	Super::BeginPlay(); // 0x1434e8890
	PlusMinusTimerRandomizationPct = FMath::Clamp(PlusMinusTimerRandomizationPct, 0, 100); // +0x2B4
	if (bStartWithTimerEnabled) // +0x2B8
	{
		Server_EnableRandomSoundTimer(); // RPC stub 0x145321e60
	}
}

