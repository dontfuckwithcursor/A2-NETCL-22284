// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Complete (mc #37 wired UA2SoundComponent::UpdateMultiplePositions 0x145420fa0): RegisterSpeakerLocation places the Gaia announcer once (first speaker), then forwards every
// NOTE:   speaker to the music manager. Ctor (default, tick disabled) and BeginPlay (parent only) are trivial.
// NOTE: CL 31419 RegisterSpeakerLocation 0x14540e610 reconstructed from the disassembly (announcer flag +0x258, god-voice flag +0xC8).
#include "UA2SpeakerManagerComponent.h"
#include "UA2AnnouncementManagerComponent.h"
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"
#include "UVoipInputComponent.h"

// ctor 0x1453e2370
UA2SpeakerManagerComponent::UA2SpeakerManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

// slot 118 (thunk to parent)
void UA2SpeakerManagerComponent::BeginPlay()
{
	Super::BeginPlay();
}

// native thunk 0x145348740, impl 0x14540e610
// thunk 0x145348740, impl 0x14540e610 (CL 31419). The first speaker places the Gaia announcer and both god-voice components (multi-position
// type 2 = AK MultiPositionType_MultiDirections, then a transform push); every later speaker adds a stationary position to them instead.
// The god voices take the speaker's location only, with fixed axes (forward +Z, up +X).
void UA2SpeakerManagerComponent::RegisterSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District)
{
	UA2AnnouncementManagerComponent* Announcer = AnnouncementManager; // +0xA8
	if (!Announcer->bGaiaAnnouncerPlaced) // +0x258
	{
		Announcer->GaiaAnnouncerSoundComponent->MultiPositionType = 2; // +0x240 -> +0x264
		Announcer->GaiaAnnouncerSoundComponent->SetWorldTransform(WorldLocation, false, nullptr, ETeleportType::None); // 0x1437e21e0
		Announcer->GaiaAnnouncerSoundComponent->UpdatePositionAndOrientation(); // 0x145420fa0, result unused
		Announcer->bGaiaAnnouncerPlaced = true;
	}
	else
	{
		const FQuat Rotation = WorldLocation.GetRotation();
		Announcer->GaiaAnnouncerSoundComponent->AddAdditionalStationarySoundPosition(WorldLocation.GetTranslation(), Rotation.GetAxisX(), Rotation.GetAxisZ()); // 0x1453e7380
	}

	MusicManager->RegisterDistrictSpeakerLocation(WorldLocation, District); // +0xB0, 0x14540e350

	if (!bGodVoicePlaced) // +0xC8
	{
		RemoteGodVoiceSoundComponent->MultiPositionType = 2; // +0xB8
		RemoteGodVoiceSoundComponent->SetWorldLocation(WorldLocation.GetTranslation(), false, nullptr, ETeleportType::None); // 0x1437e1670
		RemoteGodVoiceSoundComponent->UpdatePositionAndOrientation();
		LocalGodVoiceSoundComponent->MultiPositionType = 2; // +0xC0
		LocalGodVoiceSoundComponent->SetWorldLocation(WorldLocation.GetTranslation(), false, nullptr, ETeleportType::None);
		LocalGodVoiceSoundComponent->UpdatePositionAndOrientation();
		bGodVoicePlaced = true;
	}
	else
	{
		RemoteGodVoiceSoundComponent->AddAdditionalStationarySoundPosition(WorldLocation.GetTranslation(), FVector(0.0, 0.0, 1.0), FVector(1.0, 0.0, 0.0));
		LocalGodVoiceSoundComponent->AddAdditionalStationarySoundPosition(WorldLocation.GetTranslation(), FVector(0.0, 0.0, 1.0), FVector(1.0, 0.0, 0.0));
	}
}
