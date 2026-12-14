// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "Engine/TimerHandle.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "UA2AnnouncementManagerComponent.generated.h"

class UA2SoundComponent;
class UAkAudioEvent;

// shipping size 0x6C0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2AnnouncementManagerComponent : public USceneComponent
{
	GENERATED_BODY()
public:
	bool bGaiaAnnouncerPlaced = false; // shipping +0x258 (set by UA2SpeakerManagerComponent::RegisterSpeakerLocation 0x14540e610)
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> GaiaAnnouncerSoundComponent; // 0x0240
	UPROPERTY(EditDefaultsOnly, Category="A2")
	double TimeBetweenNonUrgentAnnouncements = 0.0; // 0x0248
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TObjectPtr<UAkAudioEvent> UrgentAnnouncementAlertSound; // 0x0250
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> GeneralAnnouncementAkEvents; // 0x02C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_GENERAL; // 0x02D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_DRIFTBALL; // 0x02E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> NewChallengeAvailableAkEvents_PARKOUR; // 0x02F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> DriftballTournamentSignUpAvailableAkEvents; // 0x0308
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventBoardsUpdatedAkEvents; // 0x0318
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_GENERAL; // 0x0328
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_DRIFTBALL; // 0x0338
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_PARKOUR; // 0x0348
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityInfoBoardsUpdatedAkEvents_CLUB; // 0x0358
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ScraprunStartsIn10MinutesAkEvents; // 0x0368
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ScraprunStartsIn5MinutesAkEvents; // 0x0378
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ScraprunStartsIn2MinutesAkEvents; // 0x0388
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityWelcomeAkEvents; // 0x0398
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_DRIFTBALL; // 0x03A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_DRIFTBALLANNEX; // 0x03B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_PARKOUR; // 0x03C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_CLUB; // 0x03D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_SCRAPRUN; // 0x03E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventStartsIn5MinsAkEvents_STATIONSPINE; // 0x03F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityNextRoundStartingNowAkEvents; // 0x0408
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventIsOverAkEvents; // 0x0418
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventAvailableAkEvents_DRIFTBALLDISTRICT; // 0x0428
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventAvailableAkEvents_DRIFTBALLANNEX; // 0x0438
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventAvailableAkEvents_CLUBDISTRICT; // 0x0448
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventAvailableAkEvents_PARKOURDISTRICT; // 0x0458
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventAvailableAkEvents_SCRAPRUNDISTRICT; // 0x0468
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventAvailableAkEvents_STATIONSPINE; // 0x0478
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents; // 0x0488
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents_DRIFTBALLDISTRICT; // 0x0498
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents_DRIFTBALLANNEX; // 0x04A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents_CLUBDISTRICT; // 0x04B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents_PARKOURDISTRICT; // 0x04C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents_SCRAPRUNDISTRICT; // 0x04D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSoonAkEvents_STATIONSPINE; // 0x04E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_GENERAL; // 0x04F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_DRIFTBALLDISTRICT; // 0x0508
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_DRIFTBALLANNEX; // 0x0518
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_CLUBDISTRICT; // 0x0528
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_PARKOURDISTRICT; // 0x0538
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_SCRAPRUNDISTRICT; // 0x0548
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventNowAkEvents_STATIONSPINE; // 0x0558
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSocialSoonAkEvents_DRIFTBALLDISTRICT; // 0x0568
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSocialSoonAkEvents_CLUBDISTRICT; // 0x0578
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSocialSoonAkEvents_PARKOURDISTRICT; // 0x0588
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSocialSoonAkEvents_SCRAPRUNDISTRICT; // 0x0598
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventSocialSoonAkEvents_STATIONSPINE; // 0x05A8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCompetitiveSoonAkEvents_DRIFTBALLDISTRICT; // 0x05B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCompetitiveSoonAkEvents_DRIFTBALLANNEX; // 0x05C8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCompetitiveSoonAkEvents_CLUBDISTRICT; // 0x05D8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCompetitiveSoonAkEvents_PARKOURDISTRICT; // 0x05E8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCompetitiveSoonAkEvents_SCRAPRUNDISTRICT; // 0x05F8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventParkourSoonAkEvents_PARKOURDISTRICT; // 0x0608
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventParkourSoonAkEvents_CLUBDISTRICT; // 0x0618
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventRacingSoonAkEvents_DRIFTBALLDISTRICT; // 0x0628
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventRacingSoonAkEvents_CLUBDISTRICT; // 0x0638
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventRacingSoonAkEvents_PARKOURDISTRICT; // 0x0648
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventRacingSoonAkEvents_SCRAPRUNDISTRICT; // 0x0658
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventRacingSoonAkEvents_STATIONSPINE; // 0x0668
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCTBSoonAkEvents_DRIFTBALLDISTRICT; // 0x0678
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCTBSoonAkEvents_CLUBDISTRICT; // 0x0688
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCTBSoonAkEvents_PARKOURDISTRICT; // 0x0698
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> CommunityEventCTBSoonAkEvents_STATIONSPINE; // 0x06A8

	UFUNCTION(BlueprintCallable, Category="A2")
	void CaptureTheBeaconEventStartingSoon(EDistrictAudioZone Location); // thunk 0x14530fa40
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityEventAvailable(EDistrictAudioZone Location); // thunk 0x14530fac0
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityEventOver(); // thunk 0x14530fb40
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityEventStartingNow(EDistrictAudioZone Location); // thunk 0x14530fb60
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityEventStartingSoon(EDistrictAudioZone Location); // thunk 0x14530fbe0
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityEventStartsIn5Mins(EDistrictAudioZone Location); // thunk 0x14530fc60
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityNextRoundStartingNow(); // thunk 0x14530fce0
	UFUNCTION(BlueprintCallable, Category="A2")
	void CommunityWelcome(); // thunk 0x14530fd00
	UFUNCTION(BlueprintCallable, Category="A2")
	void CompetitiveEventStartingSoon(EDistrictAudioZone Location); // thunk 0x14530fd20
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void DriftballTournamentSignUpAvailable(); // thunk 0x14530fda0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void EventBoardsUpdated(); // thunk 0x14480a460
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void InfoBoardsUpdated(EDistrictAudioZone Location); // thunk 0x14530fea0
	UFUNCTION(Server, Reliable, BlueprintCallable, Category="A2")
	void NewChallengeAvailable(EDistrictAudioZone Location); // thunk 0x145310060
	UFUNCTION(BlueprintCallable, Category="A2")
	void ParkourEventStartingSoon(EDistrictAudioZone Location); // thunk 0x145310100
	UFUNCTION(NetMulticast, Reliable)
	void PlayAnnouncementEvent(UAkAudioEvent* EventToPlay); // thunk 0x145310180

	UA2AnnouncementManagerComponent();

	virtual void BeginPlay() override;

	// Non-reflected members (shipping offsets)
	bool bUnknown258 = false; // shipping +0x258 (CL 31419; zeroed by the ctor, no other use found)
	FTimerHandle AnnouncementTimerHandle; // shipping +0x260 (server; looping, TimeBetweenNonUrgentAnnouncements)
	// shipping +0x268: CL 31419 ctor adds 4 null entries (3 in CL 22284); slots are filled by the queued announcements
	// (0 NewChallengeAvailable, 1 DriftballTournamentSignUpAvailable, 2 EventBoardsUpdated, 3 InfoBoardsUpdated) and played first.
	TArray<TObjectPtr<UAkAudioEvent>> PendingAnnouncements;
	// shipping +0x278 (0x50 bytes): key = address of one of the event-array UPROPERTYs (PointerHash), value = the last two
	//   indices picked from it. CL 31419: entries are added on demand with {-1, -1} by 0x14540b670 (CL 22284 prefilled them in the
	//   ctor). Used by the no-repeat picker 0x14540b760.
	struct FAnnouncementPickState
	{
		int32 LastIndex = -1;     // +0x0 (TSet element +0x08: key ptr @0, this value @8, HashNextId @0x10)
		int32 PreviousIndex = -1; // +0x4 (TSet element +0x0C)
	};
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, FAnnouncementPickState> AnnouncementArrayState;

private:
	void PlayNextAnnouncement(); // shipping 0x145401f10 (timer callback; 0x145374300[22284])
	// shipping 0x1454139f0 (CL 31419; name INFERRED): server only; (re)starts the looping AnnouncementTimerHandle timer.
	void RestartAnnouncementTimer();
	// shipping 0x14540b670 (CL 31419; name INFERRED): FindOrAdd(&Events, {-1, -1}) in AnnouncementArrayState, then the picker 0x14540b760.
	UAkAudioEvent* PickAnnouncement(const TArray<TObjectPtr<UAkAudioEvent>>& Events);
public:
	UFUNCTION(Server, Reliable)
	void PlayTier0Announcement(UAkAudioEvent* Tier0AkEvent); // thunk 0x145310210
	UFUNCTION(BlueprintCallable, Category="A2")
	void RacingEventStartingSoon(EDistrictAudioZone Location); // thunk 0x1453102a0
	UFUNCTION(BlueprintCallable, Category="A2")
	void ScraprunStartsIn10Minutes(); // thunk 0x145310320
	UFUNCTION(BlueprintCallable, Category="A2")
	void ScraprunStartsIn2Minutes(); // thunk 0x145310340
	UFUNCTION(BlueprintCallable, Category="A2")
	void ScraprunStartsIn5Minutes(); // thunk 0x145310360
	UFUNCTION(BlueprintCallable, Category="A2")
	void SocialEventStartingSoon(EDistrictAudioZone Location); // thunk 0x145310570
};
