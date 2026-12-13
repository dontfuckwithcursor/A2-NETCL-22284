// @wip (CL 31419 delta)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "UAxVOIPSubsystem.h"
#include "UA2VOIPSubsystem.generated.h"

class AVRPawn;

// shipping size 0x270
UCLASS(Blueprintable, BlueprintType, Config=Engine)
class A2_API UA2VOIPSubsystem : public UAxVOIPSubsystem
{
	GENERATED_BODY()
public:
	UA2VOIPSubsystem(); // ctor 0x145351220

	// Non-reflected (shipping offsets). +0x88: broadcast (parameterless Broadcast 0x140feb5b0) after the positional settings change
	// (UA2OnlineCommunicationsComponent::UpdateVivoxPositionalSettings 0x145217ef0); +0xE8: the Vivox fade model written there. Names INFERRED.
	TMulticastDelegate<void()> OnPositionalSettingsChanged; // +0x88
	int32 FadeModel = 0;                                    // +0xE8

	UFUNCTION(BlueprintCallable, Category="A2")
	void MutePawnForMe(AVRPawn* Pawn, bool bMute); // thunk 0x1453532c0
};
