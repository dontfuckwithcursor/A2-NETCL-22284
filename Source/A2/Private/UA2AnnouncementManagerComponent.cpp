// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// TODO(ida31419 0x14530f910): owned function CHANGED since CL 22284 (0x1452ddc20); re-reconstruct from the 31419 binary
// TODO(ida31419 0x1453e1920): owned function CHANGED since CL 22284 (0x14535ec50); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): owned function UNMATCHED since CL 22284 (0x145363850); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x14536f0c0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145374300); re-reconstruct from the 31419 binary
// TODO(ida31419 0x14540b760): cited-game function CHANGED since CL 22284 (0x1453753e0); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x145375870); re-reconstruct from the 31419 binary
// TODO(ida31419 ?): cited-game function UNMATCHED since CL 22284 (0x1453774a0); re-reconstruct from the 31419 binary
// TODO(ida31419 0x145420fa0): cited-game function CHANGED since CL 22284 (0x14537d510); re-reconstruct from the 31419 binary
// TODO(31419 reflection): reflected members/functions changed since CL 22284; header regenerated, check every use and add bodies for new UFUNCTIONs
// NOTE: Done: ctor (partial), BeginPlay (partial), PlayAnnouncementEvent_Implementation (slot 190, 0x145375870[22284]).
// NOTE: Done (bin1c): BeginPlay authority path 0x1453774a0[22284] + its timer callback 0x145374300[22284] (PlayNextAnnouncement).
// NOTE: Done (bin1 #5): ctor's +0x250 pick-state map (0x1453e1920), no-repeat picker 0x14540b760, client 15 s lambda 0x14536f0c0[22284].
// NOTE: The lambda's tail call 0x145420fa0 = UA2SoundComponent::UpdateMultiplePositions (declared by bin3 #5) is wired.
// NOTE: Finding: AActor +0x158 = Role (== ROLE_Authority checks).
#include "UA2AnnouncementManagerComponent.h"
#include "AVRPawn.h"
#include "UA2SoundComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"

// shipping 0x14540b760: random pick that avoids the last two picks (two entries simply alternate).
// NOTE: shipping loops forever for a 1-entry array on its second pick (index 0 always equals LastIndex); kept as is.
static UAkAudioEvent* PickAnnouncementEvent(const TArray<TObjectPtr<UAkAudioEvent>>& Events,
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, UA2AnnouncementManagerComponent::FAnnouncementPickState>& States)
{
	const int32 Num = Events.Num();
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
	if (Num != 1 && Num <= 0)
	{
		return nullptr;
	}
	int32 Index;
	do
	{
		// Inlined FMath::RandHelper: Min((int32)((rand() & 0x7FFF) * 0.000030518509f * Num), Num - 1), 0 when Num <= 0
		// (/fp:fast turns FRand's `/ 32767.f` into that multiply).
		Index = FMath::RandHelper(Num);
	}
	while (Index == States.FindChecked(&Events).LastIndex || Index == States.FindChecked(&Events).PreviousIndex);
	UA2AnnouncementManagerComponent::FAnnouncementPickState& State = States.FindChecked(&Events);
	const int32 OldLast = State.LastIndex;
	State.LastIndex = Index;
	State.PreviousIndex = OldLast;
	return Events[Index];
}
UA2AnnouncementManagerComponent::UA2AnnouncementManagerComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	TimeBetweenNonUrgentAnnouncements = 600.0;
	PendingAnnouncements.Init(nullptr, 3);
	// shipping 0x1453e1920: every event array except CommunityEventBoardsUpdated, ScraprunStartsIn2Minutes and CommunityWelcome
	// is registered with {-1, -1} (shipping order).
	AnnouncementArrayState.Add(&GeneralAnnouncementAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_GENERAL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_DRIFTBALL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_PARKOUR, FAnnouncementPickState());
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): AnnouncementArrayState.Add(&NewChallengeAvailableAkEvents_CLUB, FAnnouncementPickState());
	AnnouncementArrayState.Add(&DriftballTournamentSignUpAvailableAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_GENERAL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_DRIFTBALL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_PARKOUR, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityInfoBoardsUpdatedAkEvents_CLUB, FAnnouncementPickState());
	AnnouncementArrayState.Add(&ScraprunStartsIn10MinutesAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&ScraprunStartsIn5MinutesAkEvents, FAnnouncementPickState());
	// TODO(ida31419 line): does not compile against CL 31419 (member/type changed): AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_GENERAL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_DRIFTBALL, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_PARKOUR, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventStartsIn5MinsAkEvents_CLUB, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityNextRoundStartingNowAkEvents, FAnnouncementPickState());
	AnnouncementArrayState.Add(&CommunityEventIsOverAkEvents, FAnnouncementPickState());
}
// vtable slot 118, shipping 0x145363850[22284]
void UA2AnnouncementManagerComponent::BeginPlay()
{
	Super::BeginPlay();
	if (GetOwnerRole() == ROLE_Authority)
	{
		// shipping 0x1453774a0[22284] (inlined server path)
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
		return;
	}
	if (UWorld* World = GetWorld())
	{
		FTimerHandle TimerHandle;
		World->GetTimerManager().SetTimer(TimerHandle, FTimerDelegate::CreateWeakLambda(this, [this]()
		{
			// shipping 0x14536f0c0[22284] (weak lambda, vtable 0x148553660[22284])
			if (AVRPawn* LocalPawn = AVRPawn::GetLocalInstanceWithWorld(GetWorld()))
			{
				GaiaAnnouncerSoundComponent->SubscribeToPlayerEnterExitArena(LocalPawn); // 0x1453cea60
				GaiaAnnouncerSoundComponent->UpdatePositionAndOrientation(); // 0x145420fa0 (tail call; result unused)
			}
		}), 15.f, false, -1.f);
	}
}
// native thunk 0x14530fa40
void UA2AnnouncementManagerComponent::CaptureTheBeaconEventStartingSoon(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fac0
void UA2AnnouncementManagerComponent::CommunityEventAvailable(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fb40
void UA2AnnouncementManagerComponent::CommunityEventOver()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fb60
void UA2AnnouncementManagerComponent::CommunityEventStartingNow(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fbe0
void UA2AnnouncementManagerComponent::CommunityEventStartingSoon(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fc60
void UA2AnnouncementManagerComponent::CommunityEventStartsIn5Mins(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fce0
void UA2AnnouncementManagerComponent::CommunityNextRoundStartingNow()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fd00
void UA2AnnouncementManagerComponent::CommunityWelcome()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fd20
void UA2AnnouncementManagerComponent::CompetitiveEventStartingSoon(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fda0
void UA2AnnouncementManagerComponent::DriftballTournamentSignUpAvailable_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14480a460
void UA2AnnouncementManagerComponent::EventBoardsUpdated_Implementation()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x14530fea0
void UA2AnnouncementManagerComponent::InfoBoardsUpdated_Implementation(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310060
void UA2AnnouncementManagerComponent::NewChallengeAvailable_Implementation(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310100
void UA2AnnouncementManagerComponent::ParkourEventStartingSoon(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310180 (virtual slot 190, 0x145375870[22284])
void UA2AnnouncementManagerComponent::PlayAnnouncementEvent_Implementation(UAkAudioEvent* EventToPlay)
{
	if (GetOwnerRole() != ROLE_Authority)
	{
		// Shipping calls the virtual PostAkEvent (vtable +0x600) with (EventToPlay, 0, empty callback, ...).
		GaiaAnnouncerSoundComponent->PostAkEvent(EventToPlay, 0, FOnAkPostEventCallback());
	}
}

// shipping 0x145374300[22284]: server timer callback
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
		PlayAnnouncementEvent(PickAnnouncementEvent(GeneralAnnouncementAkEvents, AnnouncementArrayState));
	}
}
// native thunk 0x145310210
void UA2AnnouncementManagerComponent::PlayTier0Announcement_Implementation(UAkAudioEvent* Tier0AkEvent)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x1453102a0
void UA2AnnouncementManagerComponent::RacingEventStartingSoon(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310320
void UA2AnnouncementManagerComponent::ScraprunStartsIn10Minutes()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310340
void UA2AnnouncementManagerComponent::ScraprunStartsIn2Minutes()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310360
void UA2AnnouncementManagerComponent::ScraprunStartsIn5Minutes()
{
	// TODO: reconstruct from IDA
}

// native thunk 0x145310570
void UA2AnnouncementManagerComponent::SocialEventStartingSoon(EDistrictAudioZone Location)
{
	// TODO: reconstruct from IDA
}



