// @reconstructed (CL 31419)
// NOTE: Finding: AActor +0x158 = Role (== ROLE_Authority checks).
// NOTE: CL 31419: re-reconstructed from the 31419 binary (ctor 0x1453e1920, BeginPlay 0x1453ebe00, picker 0x14540b670/0x14540b760,
//       every announcement impl; jump tables decoded per EDistrictAudioZone).
#include "UA2AnnouncementManagerComponent.h"
#include "A2Log.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// shipping 0x14540b760 (CL 31419): random pick that avoids the last two picks (two entries simply alternate, one entry is returned
// as is). CL 31419 caps the retries at 40 (CL 22284 looped until it found a fresh index). The state entry always exists here
// (PickAnnouncement adds it first); shipping dereferences the lookup unchecked.
static UAkAudioEvent* PickAnnouncementEvent(const TArray<TObjectPtr<UAkAudioEvent>>& Events,
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, UA2AnnouncementManagerComponent::FAnnouncementPickState>& States)
{
	const int32 Num = Events.Num();
	if (Num == 1)
	{
		return Events[0];
	}
	if (Num == 2)
	{
		UA2AnnouncementManagerComponent::FAnnouncementPickState& State = States.FindChecked(&Events);
		if (State.LastIndex != 0)
		{
			State.LastIndex = 0;
			return Events[0];
		}
		State.LastIndex = 1;
		return Events[1];
	}
	int32 Index = 0;
	for (int32 Try = 0; Try < 40; ++Try)
	{
		// Inlined FMath::RandHelper: Min((int32)((rand() & 0x7FFF) * 0.000030518509f * Num), Num - 1), 0 when Num <= 0
		// (/fp:fast turns FRand's `/ 32767.f` into that multiply).
		Index = FMath::RandHelper(Num);
		if (Index != States.FindChecked(&Events).LastIndex && Index != States.FindChecked(&Events).PreviousIndex)
		{
			break;
		}
	}
	UA2AnnouncementManagerComponent::FAnnouncementPickState& State = States.FindChecked(&Events);
	const int32 OldLast = State.LastIndex;
	State.LastIndex = Index;
	State.PreviousIndex = OldLast;
	return Events[Index];
}

// shipping 0x14540b670
UAkAudioEvent* UA2AnnouncementManagerComponent::PickAnnouncement(const TArray<TObjectPtr<UAkAudioEvent>>& Events)
{
	AnnouncementArrayState.FindOrAdd(&Events, FAnnouncementPickState()); // +0x278, {-1, -1}
	return PickAnnouncementEvent(Events, AnnouncementArrayState);
}

// shipping 0x1454139f0 (inlined a second time at the end of BeginPlay)
void UA2AnnouncementManagerComponent::RestartAnnouncementTimer()
{
	if (GetOwnerRole() != ROLE_Authority)
	{
		return;
	}
	if (UWorld* World = GetWorld())
	{
		FTimerManager& TimerManager = World->GetTimerManager();
		if (TimerManager.IsTimerActive(AnnouncementTimerHandle))
		{
			TimerManager.ClearTimer(AnnouncementTimerHandle);
		}
		TimerManager.SetTimer(AnnouncementTimerHandle, FTimerDelegate::CreateUObject(this, &UA2AnnouncementManagerComponent::PlayNextAnnouncement),
			(float)TimeBetweenNonUrgentAnnouncements, true, -1.f);
	}
}

UA2AnnouncementManagerComponent::UA2AnnouncementManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	TimeBetweenNonUrgentAnnouncements = 600.0;
	// shipping 0x1453e1920 (CL 31419): four inlined Add(nullptr); the pick-state map is no longer prefilled (PickAnnouncement adds entries).
	PendingAnnouncements.Add(nullptr);
	PendingAnnouncements.Add(nullptr);
	PendingAnnouncements.Add(nullptr);
	PendingAnnouncements.Add(nullptr);
}
// vtable slot 118, shipping 0x1453ebe00 (0x145363850[22284])
void UA2AnnouncementManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwnerRole() == ROLE_Authority)
	{
		RestartAnnouncementTimer(); // 0x1454139f0
	}
	else
	{
		if (UWorld* World = GetWorld())
		{
			FTimerHandle TimerHandle;
			World->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
			{
				// shipping 0x1453f86e0 (weak lambda, vtable 0x148659770). CL 31419 drops the CL 22284 UpdateMultiplePositions tail call.
				if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld())) // 0x1455b2040
				{
					GaiaAnnouncerSoundComponent->SubscribeToPlayerEnterExitArena(LocalPawn); // 0x1453cea60
				}
			}), 15.f, false, -1.f);
		}
	}
	// Shipping repeats the server timer setup inline (same code as RestartAnnouncementTimer).
	if (GetOwnerRole() == ROLE_Authority)
	{
		if (UWorld* World = GetWorld())
		{
			FTimerManager& TimerManager = World->GetTimerManager();
			if (TimerManager.IsTimerActive(AnnouncementTimerHandle))
			{
				TimerManager.ClearTimer(AnnouncementTimerHandle);
			}
			TimerManager.SetTimer(AnnouncementTimerHandle, FTimerDelegate::CreateUObject(this, &UA2AnnouncementManagerComponent::PlayNextAnnouncement),
				(float)TimeBetweenNonUrgentAnnouncements, true, -1.f);
		}
	}
}

// native thunk 0x14530fa40
void UA2AnnouncementManagerComponent::CaptureTheBeaconEventStartingSoon(EDistrictAudioZone Location)
{
	// impl 0x1453ef230
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventCTBSoonAkEvents_DRIFTBALLDISTRICT; break; // +0x678
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventCTBSoonAkEvents_PARKOURDISTRICT; break; // +0x698
	case EDistrictAudioZone::CLUB: Events = &CommunityEventCTBSoonAkEvents_CLUBDISTRICT; break; // +0x688
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventCTBSoonAkEvents_STATIONSPINE; break; // +0x6A8
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::CaptureTheBeaconEventStartingSoon"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:490
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x14530fac0
void UA2AnnouncementManagerComponent::CommunityEventAvailable(EDistrictAudioZone Location)
{
	// impl 0x1453f08b0
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventAvailableAkEvents_DRIFTBALLDISTRICT; break; // +0x428
	case EDistrictAudioZone::DRIFTBALLANNEX: Events = &CommunityEventAvailableAkEvents_DRIFTBALLANNEX; break; // +0x438
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventAvailableAkEvents_PARKOURDISTRICT; break; // +0x458
	case EDistrictAudioZone::CLUB: Events = &CommunityEventAvailableAkEvents_CLUBDISTRICT; break; // +0x448
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventAvailableAkEvents_SCRAPRUNDISTRICT; break; // +0x468
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventAvailableAkEvents_STATIONSPINE; break; // +0x478
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::CommunityEventAvailable"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:286
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x14530fb40
void UA2AnnouncementManagerComponent::CommunityEventOver()
{
	// impl 0x1453f09f0
	PlayTier0Announcement(PickAnnouncement(CommunityEventIsOverAkEvents)); // +0x418, 0x14530f860
}

// native thunk 0x14530fb60
void UA2AnnouncementManagerComponent::CommunityEventStartingNow(EDistrictAudioZone Location)
{
	// impl 0x1453f0a20
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::GENERAL: Events = &CommunityEventNowAkEvents_GENERAL; break; // +0x4F8
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventNowAkEvents_DRIFTBALLDISTRICT; break; // +0x508
	case EDistrictAudioZone::DRIFTBALLANNEX: Events = &CommunityEventNowAkEvents_DRIFTBALLANNEX; break; // +0x518
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventNowAkEvents_PARKOURDISTRICT; break; // +0x538
	case EDistrictAudioZone::CLUB: Events = &CommunityEventNowAkEvents_CLUBDISTRICT; break; // +0x528
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventNowAkEvents_SCRAPRUNDISTRICT; break; // +0x548
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventNowAkEvents_STATIONSPINE; break; // +0x558
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::CommunityEventStartingNow"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:374
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x14530fbe0
void UA2AnnouncementManagerComponent::CommunityEventStartingSoon(EDistrictAudioZone Location)
{
	// impl 0x1453f0b70
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventSoonAkEvents_DRIFTBALLDISTRICT; break; // +0x498
	case EDistrictAudioZone::DRIFTBALLANNEX: Events = &CommunityEventSoonAkEvents_DRIFTBALLANNEX; break; // +0x4A8
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventSoonAkEvents_PARKOURDISTRICT; break; // +0x4C8
	case EDistrictAudioZone::CLUB: Events = &CommunityEventSoonAkEvents_CLUBDISTRICT; break; // +0x4B8
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventSoonAkEvents_SCRAPRUNDISTRICT; break; // +0x4D8
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventSoonAkEvents_STATIONSPINE; break; // +0x4E8
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::CommunityEventStartingSoon"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:314
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x14530fc60
void UA2AnnouncementManagerComponent::CommunityEventStartsIn5Mins(EDistrictAudioZone Location)
{
	// impl 0x1453f0cb0
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventStartsIn5MinsAkEvents_DRIFTBALL; break; // +0x3A8
	case EDistrictAudioZone::DRIFTBALLANNEX: Events = &CommunityEventStartsIn5MinsAkEvents_DRIFTBALLANNEX; break; // +0x3B8
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventStartsIn5MinsAkEvents_PARKOUR; break; // +0x3C8
	case EDistrictAudioZone::CLUB: Events = &CommunityEventStartsIn5MinsAkEvents_CLUB; break; // +0x3D8
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventStartsIn5MinsAkEvents_SCRAPRUN; break; // +0x3E8
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventStartsIn5MinsAkEvents_STATIONSPINE; break; // +0x3F8
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::CommunityEventStartsIn5Mins"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:343
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x14530fce0
void UA2AnnouncementManagerComponent::CommunityNextRoundStartingNow()
{
	// impl 0x1453f0df0
	PlayTier0Announcement(PickAnnouncement(CommunityNextRoundStartingNowAkEvents)); // +0x408, 0x14530f860
}

// native thunk 0x14530fd00
void UA2AnnouncementManagerComponent::CommunityWelcome()
{
	// impl 0x1453f0e20
	PlayTier0Announcement(PickAnnouncement(CommunityWelcomeAkEvents)); // +0x398, 0x14530f860
}

// native thunk 0x14530fd20
void UA2AnnouncementManagerComponent::CompetitiveEventStartingSoon(EDistrictAudioZone Location)
{
	// impl 0x1453f0e50
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventCompetitiveSoonAkEvents_DRIFTBALLDISTRICT; break; // +0x5B8
	case EDistrictAudioZone::DRIFTBALLANNEX: Events = &CommunityEventCompetitiveSoonAkEvents_DRIFTBALLANNEX; break; // +0x5C8
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventCompetitiveSoonAkEvents_PARKOURDISTRICT; break; // +0x5E8
	case EDistrictAudioZone::CLUB: Events = &CommunityEventCompetitiveSoonAkEvents_CLUBDISTRICT; break; // +0x5D8
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventCompetitiveSoonAkEvents_SCRAPRUNDISTRICT; break; // +0x5F8
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::CompetitiveEventStartingSoon"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:427
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x14530fda0
void UA2AnnouncementManagerComponent::DriftballTournamentSignUpAvailable_Implementation()
{
	// impl 0x1453f75a0 (vtable slot 194): queued, played by the next PlayNextAnnouncement
	if (PendingAnnouncements[1] == nullptr)
	{
		PendingAnnouncements[1] = PickAnnouncement(DriftballTournamentSignUpAvailableAkEvents); // +0x308
	}
}

// native thunk 0x14480a460
void UA2AnnouncementManagerComponent::EventBoardsUpdated_Implementation()
{
	// impl 0x1453f80d0 (vtable slot 193): queued, played by the next PlayNextAnnouncement
	if (PendingAnnouncements[2] == nullptr)
	{
		PendingAnnouncements[2] = PickAnnouncement(CommunityEventBoardsUpdatedAkEvents); // +0x318
	}
}

// native thunk 0x14530fea0
void UA2AnnouncementManagerComponent::InfoBoardsUpdated_Implementation(EDistrictAudioZone Location)
{
	// impl 0x1453fd440 (vtable slot 192): queued, played by the next PlayNextAnnouncement
	if (PendingAnnouncements[3] != nullptr)
	{
		return;
	}
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::GENERAL: Events = &CommunityInfoBoardsUpdatedAkEvents_GENERAL; break; // +0x328
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityInfoBoardsUpdatedAkEvents_DRIFTBALL; break; // +0x338
	case EDistrictAudioZone::PARKOUR: Events = &CommunityInfoBoardsUpdatedAkEvents_PARKOUR; break; // +0x348
	case EDistrictAudioZone::CLUB: Events = &CommunityInfoBoardsUpdatedAkEvents_CLUB; break; // +0x358
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::InfoBoardsUpdated_Implementation"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:231
		return;
	}
	PendingAnnouncements[3] = PickAnnouncement(*Events);
}

// native thunk 0x145310060
void UA2AnnouncementManagerComponent::NewChallengeAvailable_Implementation(EDistrictAudioZone Location)
{
	// impl 0x145401da0 (vtable slot 195): queued, played by the next PlayNextAnnouncement
	if (PendingAnnouncements[0] != nullptr)
	{
		return;
	}
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::GENERAL: Events = &NewChallengeAvailableAkEvents_GENERAL; break; // +0x2D8
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &NewChallengeAvailableAkEvents_DRIFTBALL; break; // +0x2E8
	case EDistrictAudioZone::PARKOUR: Events = &NewChallengeAvailableAkEvents_PARKOUR; break; // +0x2F8
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::NewChallengeAvailable_Implementation"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:182
		return;
	}
	PendingAnnouncements[0] = PickAnnouncement(*Events);
}

// native thunk 0x145310100
void UA2AnnouncementManagerComponent::ParkourEventStartingSoon(EDistrictAudioZone Location)
{
	// impl 0x14540b3a0
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventParkourSoonAkEvents_PARKOURDISTRICT; break; // +0x608
	case EDistrictAudioZone::CLUB: Events = &CommunityEventParkourSoonAkEvents_CLUBDISTRICT; break; // +0x618
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::ParkourEventStartingSoon"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:443
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x145310180
void UA2AnnouncementManagerComponent::PlayAnnouncementEvent_Implementation(UAkAudioEvent* EventToPlay)
{
	// impl 0x14540c4e0 (vtable slot 190; 0x145375870[22284]). CL 31419 adds the EventToPlay null check.
	if (GetOwnerRole() != ROLE_Authority && EventToPlay != nullptr)
	{
		// Shipping calls the virtual PostAkEvent (vtable +0x600) with (EventToPlay, 0, empty callback, ...).
		GaiaAnnouncerSoundComponent->PostAkEvent(EventToPlay, 0, FOnAkPostEventCallback());
	}
}

// shipping 0x145401f10 (0x145374300[22284]): server timer callback
void UA2AnnouncementManagerComponent::PlayNextAnnouncement()
{
	int32 Index = 0;
	for (; Index < PendingAnnouncements.Num(); ++Index)
	{
		if (PendingAnnouncements[Index])
		{
			PlayAnnouncementEvent(PendingAnnouncements[Index]);
			PendingAnnouncements[Index] = nullptr;
			break;
		}
	}
	if (Index == PendingAnnouncements.Num())
	{
		PlayAnnouncementEvent(PickAnnouncement(GeneralAnnouncementAkEvents)); // +0x2C8
	}
}
// native thunk 0x145310210
void UA2AnnouncementManagerComponent::PlayTier0Announcement_Implementation(UAkAudioEvent* Tier0AkEvent)
{
	// impl 0x14540c6f0 (vtable slot 191): server only. The urgent alert plays first and the announcement follows 1 s later.
	if (GetOwnerRole() != ROLE_Authority || Tier0AkEvent == nullptr)
	{
		return;
	}
	if (UrgentAnnouncementAlertSound != nullptr) // +0x250
	{
		PlayAnnouncementEvent(UrgentAnnouncementAlertSound); // 0x14530f820
		FTimerHandle TimerHandle;
		GetWorld()->GetTimerManager().SetTimer(TimerHandle, [this, Tier0AkEvent]()
		{
			PlayAnnouncementEvent(Tier0AkEvent); // TFunction thunk 0x1453ef210
		}, 1.f, false, -1.f);
	}
	else
	{
		PlayAnnouncementEvent(Tier0AkEvent);
	}
	RestartAnnouncementTimer(); // 0x1454139f0
}

// native thunk 0x1453102a0
void UA2AnnouncementManagerComponent::RacingEventStartingSoon(EDistrictAudioZone Location)
{
	// impl 0x14540e040
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventRacingSoonAkEvents_DRIFTBALLDISTRICT; break; // +0x628
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventRacingSoonAkEvents_PARKOURDISTRICT; break; // +0x648
	case EDistrictAudioZone::CLUB: Events = &CommunityEventRacingSoonAkEvents_CLUBDISTRICT; break; // +0x638
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventRacingSoonAkEvents_SCRAPRUNDISTRICT; break; // +0x658
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventRacingSoonAkEvents_STATIONSPINE; break; // +0x668
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::RacingEventStartingSoon"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:468
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}

// native thunk 0x145310320
void UA2AnnouncementManagerComponent::ScraprunStartsIn10Minutes()
{
	// impl 0x1454151d0
	PlayTier0Announcement(PickAnnouncement(ScraprunStartsIn10MinutesAkEvents)); // +0x368, 0x14530f860
}

// native thunk 0x145310340
void UA2AnnouncementManagerComponent::ScraprunStartsIn2Minutes()
{
	// impl 0x145415200
	PlayTier0Announcement(PickAnnouncement(ScraprunStartsIn2MinutesAkEvents)); // +0x388, 0x14530f860
}

// native thunk 0x145310360
void UA2AnnouncementManagerComponent::ScraprunStartsIn5Minutes()
{
	// impl 0x145415230
	PlayTier0Announcement(PickAnnouncement(ScraprunStartsIn5MinutesAkEvents)); // +0x378, 0x14530f860
}

// native thunk 0x145310570
void UA2AnnouncementManagerComponent::SocialEventStartingSoon(EDistrictAudioZone Location)
{
	// impl 0x145418820
	const TArray<TObjectPtr<UAkAudioEvent>>* Events = nullptr;
	switch (Location)
	{
	case EDistrictAudioZone::DRIFTBALLDISTRICT: Events = &CommunityEventSocialSoonAkEvents_DRIFTBALLDISTRICT; break; // +0x568
	case EDistrictAudioZone::PARKOUR: Events = &CommunityEventSocialSoonAkEvents_PARKOURDISTRICT; break; // +0x588
	case EDistrictAudioZone::CLUB: Events = &CommunityEventSocialSoonAkEvents_CLUBDISTRICT; break; // +0x578
	case EDistrictAudioZone::SCRAPRUN: Events = &CommunityEventSocialSoonAkEvents_SCRAPRUNDISTRICT; break; // +0x598
	case EDistrictAudioZone::STATIONSPINE: Events = &CommunityEventSocialSoonAkEvents_STATIONSPINE; break; // +0x5A8
	default:
		UE_LOG(LogA2Audio, Warning, TEXT("%s: No %s option available for this announcement"), *FString("UA2AnnouncementManagerComponent::SocialEventStartingSoon"),
			*StaticEnum<EDistrictAudioZone>()->GetNameByValue((int64)Location).ToString()); // A2AnnouncementManagerComponent.cpp:387
		return;
	}
	PlayTier0Announcement(PickAnnouncement(*Events)); // 0x14530f860
}



