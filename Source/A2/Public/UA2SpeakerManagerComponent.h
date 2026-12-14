// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Components/ActorComponent.h"
#include "UObject/NoExportTypes.h"
#include "UA2SpeakerManagerComponent.generated.h"

class UA2AnnouncementManagerComponent;
class UA2MusicManagerComponent;
class UVoipInputComponent;

// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2SpeakerManagerComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(Instanced)
	TObjectPtr<UA2AnnouncementManagerComponent> AnnouncementManager; // 0x00A8
	UPROPERTY(Instanced)
	TObjectPtr<UA2MusicManagerComponent> MusicManager; // 0x00B0
	UPROPERTY(Instanced)
	TObjectPtr<UVoipInputComponent> RemoteGodVoiceSoundComponent; // 0x00B8
	UPROPERTY(Instanced)
	TObjectPtr<UVoipInputComponent> LocalGodVoiceSoundComponent; // 0x00C0
	bool bGodVoicePlaced = false; // shipping +0xC8 (CL 31419; label: set once both god-voice components are moved to the first speaker)
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category="A2")
	int32 NumSpeakersTotal = 0; // 0x00CC

	UFUNCTION(BlueprintCallable, Category="A2")
	void RegisterSpeakerLocation(const FTransform& WorldLocation, EDistrictAudioZone District); // thunk 0x145348740

	UA2SpeakerManagerComponent();

	virtual void BeginPlay() override;
};
