// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxOnlineTypes.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UImGuiDebuggable.h"
#include "UAxVOIPSubsystem.generated.h"


// shipping size 0x270
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class AXONLINE_API UAxVOIPSubsystem : public UGameInstanceSubsystem, public IImGuiDebuggable
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadOnly, Category="A2")
	double LocalUserAudioPeakInDecibels = 0.0; // 0x0050
	UPROPERTY(BlueprintReadOnly, Category="A2")
	TArray<FString> PositionalChannelParticipants; // 0x00A0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 AudibleDistance = 0; // 0x01A8
	UPROPERTY(EditAnywhere, Category="A2")
	double AudioFadeIntensityByDistance = 0.0; // 0x01B0
	UPROPERTY(EditAnywhere, Category="A2")
	int32 ConversationalDistance = 0; // 0x01B8
	UPROPERTY(Config)
	FString Domain; // 0x01C0
	UPROPERTY(Config)
	FString Issuer; // 0x01E0
	UPROPERTY(Config)
	FString Server; // 0x0230
	UPROPERTY(Config)
	FString SigningKey; // 0x0240

	UFUNCTION(BlueprintCallable, Category="A2")
	void MuteInput(const bool bMute); // thunk 0x1452195d0, impl 0x145214fa0 (Vivox client +0x260 -> vt+0x28 input devices -> vt+0x58 SetMuted)

	// 0x145214fe0 (non-reflected; name INFERRED): the same on the output devices (client vt+0x30).
	void MuteOutput(const bool bMute);
	// 0x1452176f0 / 0x145217840 (non-reflected; names INFERRED): while the Vivox login (+0x250 == 1) and session (+0x268, state 2) are
	// up, switch transmission to the global channel (+0x108, input volume -7) and back to the normal channel (+0xB8, volume 0).
	void StartGlobalVoice();
	void StopGlobalVoice();
};
