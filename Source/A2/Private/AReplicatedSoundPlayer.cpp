// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453036d0); re-reconstruct from the 31419 binary
// NOTE: done: ctor, GetLifetimeReplicatedProps, BeginPlay, Client_StartSound_Implementation, Client_StopSound_Implementation,
// NOTE: MuteSound, OnRep_SoundPlaying, RestartSound, UnmuteSound (all of it). mc helper #4, offline capstone (pedis).
// NOTE: ictor 0x14538cb20 -> ctor 0x1454659a0 (FObjectInitializer forwarded to AActor(const FObjectInitializer&) 0x1434e0cc0).
// NOTE: Own overrides (overrides.json): slot 62 GLRP 0x145479080, 84 ValidateGeneratedRepEnums 0x14538d940 (UHT-generated),
// NOTE: 114 BeginPlay 0x14546d340; new slots 227 Client_StopSound_Implementation 0x145470990, 228 Client_StartSound_Implementation 0x1454708b0.
// NOTE: UHT callers: 0x14538d6d0 Client_StartSound (IDA had it misnamed "UnmuteSound"), 0x14538d710 DelayOnGameStartBeforeStartingSound,
// NOTE: 0x14538d750 StartSound. UnmuteSound impl is 0x145492660 (thunk tail-jump). 0x1437194d0 = UAudioComponent::SetSound.
// NOTE: UWorld+0x160 = GameState; GameState vslot 228 (+0x720) = AGameStateBase::GetServerWorldTimeSeconds.
// NOTE: No non-reflected members (AActor ends 0x298, reflected members cover 0x298..0x2C8). No tick settings in the ctor.
// NOTE: Header default initializers on soundStartTime/playOnStart/shouldLoop/muted (generated) emit zero-stores the shipping ctor
// NOTE: lacks (it only zeroes sounds and isSoundPlaying); left as-is because they sit on UPROPERTY lines (rule 2).
#include "AReplicatedSoundPlayer.h"
#include "Net/UnrealNetwork.h"
#include "Components/AudioComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/GameStateBase.h"
#include "Sound/SoundWave.h"

#if !WITH_EDITORONLY_DATA && !WITH_CASE_PRESERVING_NAME
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, sound) == 0x2A0, "AReplicatedSoundPlayer::sound +0x2A0");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, soundWave) == 0x2A8, "AReplicatedSoundPlayer::soundWave +0x2A8");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, sounds) == 0x2B0, "AReplicatedSoundPlayer::sounds +0x2B0");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, mesh) == 0x2C0, "AReplicatedSoundPlayer::mesh +0x2C0");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, soundStartTime) == 0x2C8, "AReplicatedSoundPlayer::soundStartTime +0x2C8");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, isSoundPlaying) == 0x2CC, "AReplicatedSoundPlayer::isSoundPlaying +0x2CC");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, playOnStart) == 0x2CD, "AReplicatedSoundPlayer::playOnStart +0x2CD");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, shouldLoop) == 0x2CE, "AReplicatedSoundPlayer::shouldLoop +0x2CE");
static_assert(STRUCT_OFFSET(AReplicatedSoundPlayer, muted) == 0x2CF, "AReplicatedSoundPlayer::muted +0x2CF");
static_assert(sizeof(AReplicatedSoundPlayer) == 0x2D0, "AReplicatedSoundPlayer size 0x2D0");
#endif
// ctor 0x1454659a0. Subobject names are ANSI literals (FName ctor 0x141149d20).
AReplicatedSoundPlayer::AReplicatedSoundPlayer(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	mesh = CreateDefaultSubobject<UStaticMeshComponent>("mesh");
	sound = CreateDefaultSubobject<UAudioComponent>("soundComponent");
	SetRootComponent(mesh); // 0x143510cc0
	bReplicates = true; // direct bitfield write: AActor+0x63 |= 8
}
// 0x145479080. Registration order as in shipping.
void AReplicatedSoundPlayer::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps); // AActor 0x1434fa1c0
	DOREPLIFETIME(AReplicatedSoundPlayer, soundStartTime);
	DOREPLIFETIME(AReplicatedSoundPlayer, isSoundPlaying);
	DOREPLIFETIME(AReplicatedSoundPlayer, sound);
	DOREPLIFETIME(AReplicatedSoundPlayer, sounds);
	DOREPLIFETIME(AReplicatedSoundPlayer, soundWave);
}

// 0x14546d340
void AReplicatedSoundPlayer::BeginPlay()
{
	Super::BeginPlay(); // AActor 0x1434e8890
	// Shipping tests this for null (test rbx,rbx @0x145417efe[22284]) before the inlined HasAuthority() (Role +0x158 == 3).
	if (this != nullptr && HasAuthority() && playOnStart && !isSoundPlaying)
	{
		soundStartTime = static_cast<float>(GetWorld()->GetGameState()->GetServerWorldTimeSeconds());
		isSoundPlaying = true;
		StartSound();
	}
}
// native thunk 0x145353390
// native thunk 0x1453036d0[22284] -> vslot 228, 0x1454708b0
void AReplicatedSoundPlayer::Client_StartSound_Implementation(USoundWave* soundWaveArg)
{
	if (!muted && isSoundPlaying && sound && GetWorld() && GetWorld()->GetGameState())
	{
		sound->SetSound(soundWaveArg);
		// FadeIn(5.0f @0x147388294[22284], 1.0f @0x14733d7ec[22284], StartTime computed in double then cvtsd2ss, Linear)
		sound->FadeIn(5.0f, 1.0f, static_cast<float>(GetWorld()->GetGameState()->GetServerWorldTimeSeconds() - soundStartTime));
	}
}

// native thunk 0x1434525e0 -> vslot 227, 0x145470990
void AReplicatedSoundPlayer::Client_StopSound_Implementation()
{
	sound->Stop();
}

// native thunk 0x14538e400 -> 0x14547ddd0
void AReplicatedSoundPlayer::MuteSound()
{
	sound->Stop();
	muted = true;
}

// native thunk 0x14538e460 -> 0x14547f900
void AReplicatedSoundPlayer::OnRep_SoundPlaying()
{
	if (isSoundPlaying && sound && GetWorld() && GetWorld()->GetGameState())
	{
		Client_StartSound(soundWave);
	}
	else if (isSoundPlaying && sound)
	{
		DelayOnGameStartBeforeStartingSound();
	}
}

// native thunk 0x14538e580 -> 0x145483b10
void AReplicatedSoundPlayer::RestartSound()
{
	soundStartTime = static_cast<float>(GetWorld()->GetGameState()->GetServerWorldTimeSeconds());
	StartSound();
}

// native thunk 0x14538ed60 -> 0x145492660
void AReplicatedSoundPlayer::UnmuteSound()
{
	muted = false;
	if (isSoundPlaying)
	{
		Client_StartSound(soundWave);
	}
}

