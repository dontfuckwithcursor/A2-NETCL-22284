// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/SceneComponent.h"
#include "Engine/TimerHandle.h"
#include "UA2MusicManagerComponent.generated.h"

class UA2SoundComponent;
class UAkAudioEvent;

// shipping size 0x410
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2MusicManagerComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> GeneralStationMusicComponent; // 0x0240
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> DriftballDistrictMusicComponent; // 0x0248
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> ParkourDistrictMusicComponent; // 0x0250
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> ClubDistrictMusicComponent; // 0x0258
	UPROPERTY(Instanced)
	TObjectPtr<UA2SoundComponent> DelayedMusicSource; // 0x0260
	// Non-reflected state (ctor 0x1453e2080), CL 31419 offsets. Names INFERRED.
	struct FTrackHistory
	{
		int32 LastIndex = -1;     // +0x00
		int32 PreviousIndex = -1; // +0x04
	};
	TMap<const TArray<TObjectPtr<UAkAudioEvent>>*, FTrackHistory> TrackHistory; // +0x268, one entry per district track list
	TMap<EDistrictAudioZone, FTimerHandle> DistrictTimers;                     // +0x2B8, one per district
	TMap<EDistrictAudioZone, int32> UnknownMap308;                             // +0x308: default-initialised only (no reader found; value type unknown)
	TMap<EDistrictAudioZone, bool> DistrictSpeakerPlaced;                       // +0x358, one per district
	bool bStationMusicEnabled = true;                                           // +0x3A8 (ctor 1; Enable/DisableStationMusic; gates PlayNextDistrictTrack)
	UPROPERTY(EditDefaultsOnly, Category="A2")
	double MinSecondsBetweenMusicStarts = 0.0; // 0x03B0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	double MaxSecondsBetweenMusicStarts = 0.0; // 0x03B8
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> GeneralStationTracks; // 0x03C0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> DriftballDistrictTracks; // 0x03D0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ParkourDistrictTracks; // 0x03E0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> ClubDistrictTracks; // 0x03F0
	UPROPERTY(EditDefaultsOnly, Category="A2")
	TArray<TObjectPtr<UAkAudioEvent>> DriftballDistrictTracksDelayed; // 0x0400

	UFUNCTION(BlueprintCallable, Category="A2")
	void DisableStationMusic(); // thunk 0x145322850
	UFUNCTION(BlueprintCallable, Category="A2")
	void EnableStationMusic(); // thunk 0x145322870
	UFUNCTION(NetMulticast, Reliable)
	void PlayDistrictMusic(UAkAudioEvent* EventToPlay, EDistrictAudioZone District); // thunk 0x145323de0

	UA2MusicManagerComponent();

	virtual void BeginPlay() override;

	// 0x145376820[22284]: called by UA2SpeakerManagerComponent::RegisterSpeakerLocation
	void RegisterDistrictSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District);

private:
	// 0x145414390: server-side per-district music scheduling, called from BeginPlay for districts 1..3
	void StartDistrictMusicSchedule(EDistrictAudioZone District);
	// 0x145406c60: the district timer callback: picks a track (0x14540b760), multicasts it, reschedules.
	void PlayNextDistrictTrack(EDistrictAudioZone District);
	// 0x14540b760: two tracks alternate; three or more are drawn at random, never repeating the last two picks.
	UAkAudioEvent* PickNextTrack(const TArray<TObjectPtr<UAkAudioEvent>>* Tracks);

};
