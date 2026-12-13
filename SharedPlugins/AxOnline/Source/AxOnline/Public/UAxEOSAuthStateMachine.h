// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "AxOnlineTypes.h"
#include "UAxAuthStateMachine.h"
#include "UAxEOSAuthStateMachine.generated.h"


// shipping size 0xD0
UCLASS(Blueprintable, BlueprintType)
class AXONLINE_API UAxEOSAuthStateMachine : public UAxAuthStateMachine
{
	GENERATED_BODY()

public:
	// Non-reflected (ctor 0x14520a6b0 zeroes +0x80..+0xC8). Names INFERRED.
	uint8 Pad_0080[0x30] = {};               // +0x80..+0xAF: state data of the Meta user / nonce steps (not decoded)
	FString EOSAccountId;                    // +0xB0 (copied to UA2AuthSubsystem::EOSAccountId by its completion handler 0x145218d30)
	TArray<TSharedPtr<FA2AuthState>> States; // +0xC0 (built by Initialize 0x145212520, released by Deinitialize 0x1452102d0)
};
