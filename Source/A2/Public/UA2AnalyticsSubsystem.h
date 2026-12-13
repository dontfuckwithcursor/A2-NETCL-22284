// @wip (CL 31419 delta; was @reconstructed in CL 22284)
// Generated from shipping reflection data. Layouts/flags are original; code is reconstructed.
#pragma once

#include "CoreMinimal.h"
#include "A2Types.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UA2AnalyticsSubsystem.generated.h"


// shipping size 0x30
UCLASS(Blueprintable, BlueprintType)
class A2_API UA2AnalyticsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="A2")
	void SendEvent(const FString& EventName, const TMap<FString, FString>& Parms); // thunk 0x145310380

	virtual void Initialize(FSubsystemCollectionBase& Collection) override; // slot 88, 0x1454c3fb0
};
