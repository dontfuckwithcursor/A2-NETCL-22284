// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14540e610): cited-game function CHANGED since CL 22284 (0x145376ae0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function CHANGED since CL 22284 (0x145376b27); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420fa0): cited-game function CHANGED since CL 22284 (0x14537d510); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Complete (mc #37 wired UA2SoundComponent::UpdateMultiplePositions 0x145420fa0): RegisterSpeakerLocation places the Gaia announcer once (first speaker), then forwards every
// NOTE:   speaker to the music manager. Ctor (default, tick disabled) and BeginPlay (parent only) are trivial.
// NOTE: Needs UA2AnnouncementManagerComponent::bGaiaAnnouncerPlaced (non-reflected bool at +0x230) - added to that header.
#include "UA2SpeakerManagerComponent.h"
#include "UA2AnnouncementManagerComponent.h"
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"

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
// TODO(31419 layout): this is still the CL 22284 body. 0x14540e610 places the announcer differently (first call: SetWorldTransform then
// +0x258 = true; later calls: an orientation-only stationary position via 0x1453e7380), calls the music manager through 0x14540e350
// (+0xB0) and places two new sound components (+0xB8 / +0xC0, flag +0xC8). Not reconstructed yet.
void UA2SpeakerManagerComponent::RegisterSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District)
{
	UA2AnnouncementManagerComponent* Announcer = AnnouncementManager;
	if (!Announcer->bGaiaAnnouncerPlaced)
	{
		const FQuat Rotation = WorldLocation.GetRotation();
		const FVector UpVector = Rotation.GetAxisZ();
		const FVector FwdVector = Rotation.GetAxisX();
		const FVector Position = WorldLocation.GetTranslation();
		Announcer->GaiaAnnouncerSoundComponent->AddAdditionalStationarySoundPosition(Position, FwdVector, UpVector);
		Announcer->GaiaAnnouncerSoundComponent->SetWorldTransform(WorldLocation, false, nullptr, ETeleportType::None);
		Announcer->GaiaAnnouncerSoundComponent->UpdatePositionAndOrientation(); // 0x145420fa0 (0x145376b27[22284]), result unused
		Announcer->bGaiaAnnouncerPlaced = true;
	}
	MusicManager->RegisterDistrictSpeakerLocation(WorldLocation, District);
}
