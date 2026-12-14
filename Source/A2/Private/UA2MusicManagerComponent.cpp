// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x145209ae0): cited-game function CHANGED since CL 22284 (0x1452ed880); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14534e290); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e2080): owned function CHANGED since CL 22284 (0x14535fe50); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540b760): cited-game function CHANGED since CL 22284 (0x1453753e0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145414390): cited-game function CHANGED since CL 22284 (0x1453779d0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420fa0): cited-game function CHANGED since CL 22284 (0x14537d510); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: PlayDistrictMusic_Implementation (slot 190), BeginPlay control flow, ctor scalar defaults.
// NOTE: Done: ctor containers (+0x258 TrackHistory, +0x2A8 DistrictTimers, +0x348 DistrictSpeakerPlaced), BeginPlay client timer (20 s),
// NOTE:   RegisterDistrictSpeakerLocation 0x14540e350, StartDistrictMusicSchedule 0x145414390 (+ PlayNextDistrictTrack 0x145406c60, PickNextTrack
// NOTE:   0x14540b760). The dtor 0x145209ae0 only destroys the containers.
// NOTE: Finding: PlayDistrictMusic also triggers the matching "delayed" Driftball track on DelayedMusicSource when the played
// NOTE:   event is DriftballDistrictTracks[0..2] (indices are not bounds-checked in shipping).
#include "UA2MusicManagerComponent.h"
#include "UA2SoundComponent.h"
#include "AkGameObject.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "AVRPawn.h"

// ctor 0x1453e2080 (default ctor via FObjectInitializer::Get)
UA2MusicManagerComponent::UA2MusicManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	MinSecondsBetweenMusicStarts = 600.0;
	MaxSecondsBetweenMusicStarts = 900.0;
	// 0x1453e2080: bStationMusicEnabled (+0x3A8) starts true (member initializer); TrackHistory gets one {-1, -1} entry per track list, DistrictSpeakerPlaced a false
	// entry and DistrictTimers an empty handle for each district 0..3.
	TrackHistory.Add(&GeneralStationTracks, FTrackHistory());
	TrackHistory.Add(&DriftballDistrictTracks, FTrackHistory());
	TrackHistory.Add(&ParkourDistrictTracks, FTrackHistory());
	TrackHistory.Add(&ClubDistrictTracks, FTrackHistory());
	for (uint8 District = 0; District != 4; ++District)
	{
		DistrictSpeakerPlaced.Add(static_cast<EDistrictAudioZone>(District), false);
	}
	for (uint8 District = 0; District != 4; ++District)
	{
		DistrictTimers.Add(static_cast<EDistrictAudioZone>(District), FTimerHandle());
	}
}
// slot 118, 0x1453ec1d0
void UA2MusicManagerComponent::BeginPlay()
{
	Super::BeginPlay();

	if (GetOwner()->GetLocalRole() == ROLE_Authority)
	{
		for (uint8 District = 0; District != 4; ++District)
		{
			if (District != 0)
			{
				StartDistrictMusicSchedule(static_cast<EDistrictAudioZone>(District));
			}
		}
		return;
	}

	if (UWorld* World = GetWorld())
	{
		// 0x145363e0a[22284]..0x145363e9a[22284]: a one-shot 20 s timer (handle kept in a local) whose weak-this lambda (instance vtable 0x1486597d8,
		// body 0x1453e65f0) subscribes every music source to the local pawn's arena enter/exit events and refreshes its Wwise position.
		FTimerHandle Handle;
		World->GetTimerManager().SetTimer(Handle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
			{
				for (UA2SoundComponent* Source : { DriftballDistrictMusicComponent.Get(), ParkourDistrictMusicComponent.Get(), ClubDistrictMusicComponent.Get(),
					GeneralStationMusicComponent.Get(), DelayedMusicSource.Get() })
				{
					Source->SubscribeToPlayerEnterExitArena(LocalPawn);
					Source->UpdatePositionAndOrientation(); // 0x145420fa0
				}
			}
		}), 20.0f, false, -1.0f);
	}
}
// native thunk 0x145322850, impl 0x1453f3fc0
void UA2MusicManagerComponent::DisableStationMusic()
{
	bStationMusicEnabled = false; // impl 0x1453f3fc0, +0x3A8
}

// native thunk 0x145322870, impl 0x144996ae0
void UA2MusicManagerComponent::EnableStationMusic()
{
	bStationMusicEnabled = true; // impl 0x144996ae0, +0x3A8
}

// slot 190 (PlayDistrictMusic_Implementation), 0x14540c530
void UA2MusicManagerComponent::PlayDistrictMusic_Implementation(UAkAudioEvent* EventToPlay, EDistrictAudioZone District)
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		UA2SoundComponent* Source;
		switch (District)
		{
		case EDistrictAudioZone::DRIFTBALLDISTRICT: Source = DriftballDistrictMusicComponent; break;
		case EDistrictAudioZone::PARKOUR:   Source = ParkourDistrictMusicComponent; break;
		case EDistrictAudioZone::CLUB:      Source = ClubDistrictMusicComponent; break;
		default:                            Source = GeneralStationMusicComponent; break;
		}
		Source->PostAkEvent(EventToPlay, 0, FOnAkPostEventCallback());
	}

	UAkAudioEvent* DelayedEvent;
	if (EventToPlay == DriftballDistrictTracks[0])
	{
		DelayedEvent = DriftballDistrictTracksDelayed[0];
	}
	else if (EventToPlay == DriftballDistrictTracks[1])
	{
		DelayedEvent = DriftballDistrictTracksDelayed[1];
	}
	else if (EventToPlay == DriftballDistrictTracks[2])
	{
		DelayedEvent = DriftballDistrictTracksDelayed[2];
	}
	else
	{
		return;
	}
	DelayedMusicSource->PostAkEvent(DelayedEvent, 0, FOnAkPostEventCallback());
}


// 0x145376820[22284]
void UA2MusicManagerComponent::RegisterDistrictSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District)
{
	// 0x14540e350 (CL 31419). DistrictSpeakerPlaced (+0x348) is filled for every district by the ctor; shipping dereferences the lookup
	// unchecked (null when the key is missing).
	const bool* bPlaced = DistrictSpeakerPlaced.Find(District);
	if (bPlaced != nullptr && *bPlaced)
	{
		// further speakers of the district become extra stationary positions, oriented like this component
		UA2SoundComponent* Source;
		switch (District)
		{
		case EDistrictAudioZone::DRIFTBALLDISTRICT: Source = DriftballDistrictMusicComponent; break; // +0x248
		case EDistrictAudioZone::PARKOUR:           Source = ParkourDistrictMusicComponent; break;   // +0x250
		case EDistrictAudioZone::CLUB:              Source = ClubDistrictMusicComponent; break;      // +0x258
		default:                                    Source = GeneralStationMusicComponent; break;    // +0x240
		}
		Source->AddAdditionalStationarySoundPosition(WorldLocation.GetTranslation(), GetForwardVector(), GetUpVector()); // 0x1437cfec0, 0x1437812f0, 0x1453e7380
		return;
	}
	// the first speaker moves the district source there (DRIFTBALLANNEX and the later districts have no source of their own)
	UA2SoundComponent* Source = nullptr;
	switch (District)
	{
	case EDistrictAudioZone::GENERAL:           Source = GeneralStationMusicComponent; break;
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Source = DriftballDistrictMusicComponent; break;
	case EDistrictAudioZone::PARKOUR:           Source = ParkourDistrictMusicComponent; break;
	case EDistrictAudioZone::CLUB:              Source = ClubDistrictMusicComponent; break;
	default: break;
	}
	if (Source != nullptr)
	{
		Source->SetWorldLocation(WorldLocation.GetTranslation(), false, nullptr, ETeleportType::None); // 0x1437e1670
		Source->UpdatePositionAndOrientation(); // 0x145420fa0
	}
	DistrictSpeakerPlaced.FindOrAdd(District) = true;
}
// 0x145414390
void UA2MusicManagerComponent::StartDistrictMusicSchedule(EDistrictAudioZone District)
{
	if (GetOwner()->GetLocalRole() != ROLE_Authority)
	{
		return;
	}
	UWorld* World = GetWorld();
	if (World == nullptr)
	{
		return;
	}
	FTimerManager& TimerManager = World->GetTimerManager();
	FTimerHandle& Handle = DistrictTimers.FindOrAdd(District); // +0x2A8 (unchecked in shipping)
	// an existing, non-paused timer is cleared first (FindTimer 0x145f80870[22284] status byte +1 != Paused)
	if (TimerManager.TimerExists(Handle) && !TimerManager.IsTimerPaused(Handle))
	{
		TimerManager.ClearTimer(Handle); // 0x145f8bfb0[22284]
	}
	Handle.Invalidate();
	// rate = Min + (Max - Min) * FRand (rand() & 0x7FFF scaled by 0x1473C6D8C[22284]), computed in double and narrowed to float
	const float RandomUnit = (float)(rand() & 0x7FFF) * (1.0f / 32767.0f);
	const float Rate = (float)(MinSecondsBetweenMusicStarts + (double)RandomUnit * (MaxSecondsBetweenMusicStarts - MinSecondsBetweenMusicStarts));
	// delegate instance vtable 0x1485B3798[22284]: UObject method 0x145406c60 with the district as payload
	TimerManager.SetTimer(Handle, FTimerDelegate::CreateUObject(this, &UA2MusicManagerComponent::PlayNextDistrictTrack, District), Rate, false, -1.0f);
}
// 0x145406c60
void UA2MusicManagerComponent::PlayNextDistrictTrack(EDistrictAudioZone District)
{
	// CL 31419: only while station music is enabled, and only for the four districts that have track lists
	if (bStationMusicEnabled) // +0x3A8
	{
		const TArray<TObjectPtr<UAkAudioEvent>>* Tracks = nullptr;
		switch (District)
		{
		case EDistrictAudioZone::GENERAL:           Tracks = &GeneralStationTracks; break;    // +0x3C0
		case EDistrictAudioZone::DRIFTBALLDISTRICT: Tracks = &DriftballDistrictTracks; break; // +0x3D0
		case EDistrictAudioZone::PARKOUR:           Tracks = &ParkourDistrictTracks; break;   // +0x3E0
		case EDistrictAudioZone::CLUB:              Tracks = &ClubDistrictTracks; break;      // +0x3F0
		default: break;
		}
		if (Tracks != nullptr)
		{
			PlayDistrictMusic(PickNextTrack(Tracks), District); // 0x14540b760 (TrackHistory +0x268), multicast caller 0x145321e10
		}
	}
	StartDistrictMusicSchedule(District); // 0x145414390
}
// 0x14540b760
UAkAudioEvent* UA2MusicManagerComponent::PickNextTrack(const TArray<TObjectPtr<UAkAudioEvent>>* Tracks)
{
	const int32 Num = Tracks->Num();
	FTrackHistory& History = TrackHistory.FindOrAdd(Tracks); // shipping reads the entry unchecked
	if (Num <= 0)
	{
		return nullptr;
	}
	if (Num == 2)
	{
		// alternate
		if (History.LastIndex != 0)
		{
			History.LastIndex = 0;
			return (*Tracks)[0];
		}
		History.LastIndex = 1;
		return (*Tracks)[1];
	}
	if (Num == 1)
	{
		// Deviation: shipping draws in the loop below for one track too, which never terminates once LastIndex is 0.
		History.PreviousIndex = History.LastIndex;
		History.LastIndex = 0;
		return (*Tracks)[0];
	}
	int32 Index;
	do
	{
		Index = FMath::Min((int32)((float)(rand() & 0x7FFF) * 0.000030518509f * (float)Num), Num - 1);
	}
	while (Index == History.LastIndex || Index == History.PreviousIndex);
	History.PreviousIndex = History.LastIndex;
	History.LastIndex = Index;
	return (*Tracks)[Index];
}
