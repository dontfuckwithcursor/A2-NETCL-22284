// @wip NOT COMPLETE: overrides 88/89/90/99 need the UAxAuthStateMachine framework (see the .cpp)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxOnlineTypes.h"
#include "UAxAuthStateMachine.h"
#include "UAxMothershipAuthStateMachine.generated.h"


// shipping size 0x110
UCLASS(Blueprintable, BlueprintType)
class AXONLINE_API UAxMothershipAuthStateMachine : public UAxAuthStateMachine
{
	GENERATED_BODY()

public:
	// Non-reflected (the ictor zeroes +0x80..+0x10F). Read by UA2AuthSubsystem's completion handler 0x14542b3f0[22284]. Names INFERRED.
	FString PlatformAccountId;  // +0x80  -> UA2AuthSubsystem::PlatformAccountId
	FString DisplayName;        // +0x90  -> UA2AuthSubsystem::DisplayName
	uint8 Pad_00A0[0x30] = {};  // +0xA0..+0xCF (not decoded)
	FString MothershipId;       // +0xD0  -> UA2AuthSubsystem::MothershipId
	FString MothershipToken;    // +0xE0  -> UA2AuthSubsystem::MothershipToken
	TArray<FString> PlayerTags; // +0xF0  -> UA2AuthSubsystem::PlayerTags
	uint8 Pad_0100[0x10] = {};  // +0x100..+0x10F (not decoded)
};
