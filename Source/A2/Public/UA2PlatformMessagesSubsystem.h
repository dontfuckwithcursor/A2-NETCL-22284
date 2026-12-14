// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2PlatformMessagesSubsystem.generated.h"


// shipping size 0x38
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2PlatformMessagesSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, Category="A2")
	bool bShouldCreate = false; // 0x0030

	UFUNCTION(BlueprintCallable, Category="A2")
	virtual void StartMessagePump(); // thunk 0x14208cd30 (shared thunk, calls vtable slot 90 -> 0x145328b00)
	UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category="A2")
	void StartMessagePump_BP();
};
