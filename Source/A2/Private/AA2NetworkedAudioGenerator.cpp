#include "AA2NetworkedAudioGenerator.h"
#include "UA2SoundComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include <xmmintrin.h>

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

// 0x14540b760 (template helper, name INFERRED): a random element that is neither of the last two picked for this array (up to 40
// tries), with fixed answers for one and two elements.
template <typename T>
static T GetRandomElementAvoidingRepeats(const TArray<T>& Array, TMap<const void*, FA2RandomPickHistory>& History)
{
	const int32 Num = Array.Num();
	if (Num == 1)
	{
		return Array[0];
	}
	if (Num == 2)
	{
		FA2RandomPickHistory* Entry = History.Find(&Array);
		if (Entry->Last != 0)
		{
			Entry->Last = 0;
			return Array[0];
		}
		Entry->Last = 1;
		return Array[1];
	}
	if (Num <= 0)
	{
		return T();
	}
	int32 Index = 0;
	for (int32 Try = 0; Try < 40; ++Try)
	{
		Index = FMath::RandHelper(Array.Num());
		const FA2RandomPickHistory* Entry = History.Find(&Array);
		if (Index != Entry->Last && Index != Entry->SecondLast)
		{
			break;
		}
	}
	FA2RandomPickHistory* Entry = History.Find(&Array);
	const int32 PreviousLast = Entry->Last;
	Entry->Last = Index;
	History.Find(&Array)->SecondLast = PreviousLast;
	return Array[Index];
}

// native thunk 0x14349d720, impl (vtable slot 229) 0x145415640: restarts the random-sound timer with SecondsBetweenRandomSounds
// +- PlusMinusTimerRandomizationPct percent; each firing plays one sound to everyone and schedules the next.
void AA2NetworkedAudioGenerator::Server_EnableRandomSoundTimer_Implementation()
{
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	FTimerManager& TimerManager = World->GetTimerManager(); // 0x144029540
	if (TimerManager.TimerExists(RandomSoundTimerHandle) && !TimerManager.IsTimerPaused(RandomSoundTimerHandle)) // +0x318, 0x143fada60
	{
		World->GetTimerManager().ClearTimer(RandomSoundTimerHandle); // 0x143fb8fa0, then invalidated
	}
	const float Spread = (float)PlusMinusTimerRandomizationPct * 0.01f * (float)SecondsBetweenRandomSounds; // +0x2B4, +0x2B0
	const int32 Range = _mm_cvt_ss2si(_mm_set_ss(Spread + Spread + 0.5f)) >> 1; // inlined UE4-style RoundToInt
	const int32 Delay = FMath::RandRange(SecondsBetweenRandomSounds - Range, SecondsBetweenRandomSounds + Range);
	World->GetTimerManager().SetTimer(RandomSoundTimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
	{
		// lambda 0x145407d10
		RandomPickHistory.FindOrAdd(&RandomSoundsArray, FA2RandomPickHistory()); // +0x2C0, 0x14124c220
		Multicast_PlaySound(GetRandomElementAvoidingRepeats(RandomSoundsArray, RandomPickHistory)); // 0x14540b760, RPC stub 0x145321d80
		Server_EnableRandomSoundTimer(); // RPC stub 0x145321e60
	}), (float)Delay, false, -1.f); // 0x143fb9430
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

